#include "game.h"

/* The Y components of the mouse position and mouse move, the words after g_mouseX and g_mouseMoveX. */
static f32 *MouseYRef(void)
{
    return (f32 *)((u8 *)&g_mouseX + 4);
}

static f32 *MouseMoveYRef(void)
{
    return (f32 *)((u8 *)&g_mouseMoveX + 4);
}

/* A LibWinItem word declared as u32 that holds an f32 (LibWinItem.extra is a limit). */
static f32 ItemExtraF(const LibWinItem *item)
{
    return *(const f32 *)&item->extra;
}

/* List box words the struct does not declare, as byte offsets from the list. */
static s32 *ListWord(LibListView *list, u32 offset)
{
    return (s32 *)((u8 *)list + offset);
}

/* The SH4 converts only signed values, so a float from 2^31 up is shifted down by 2^32 and wraps back on the cast. */
static u32 FloatToU32(f32 value)
{
    if (!(value < 2147483648.0f)) {
        value = value - 4294967296.0f;
    }
    return (u32)sh4_ftrc(value);
}

/* Lerp progress along a bar: the mouse offset and the bar length are truncated to whole pixels. */
static f32 BarProgress(f32 from, f32 to, f32 start, f32 mouse, f32 end)
{
    s32 length = sh4_ftrc(end - start);
    s32 offset = sh4_ftrc(mouse - start);

    return Math_LerpProgress(from, to, (f32)length, (f32)offset);
}

static void CaptureMouse(LibWindow *window, s32 hit_id)
{
    g_fileDlgPreviewIndex = hit_id;
    g_libCaptureWindow = window;
}

/* Hover and event state while a button is held over an item. Returns 1 when the press is finished, else 0 and the
 * item's control runs. */
static s32 TrackHeldPress(LibWindow *window, s32 hit_id, u32 buttons)
{
    LibWinItem *item = &window->items[hit_id];

    if (g_libMouseHeld != 0) {
        if (window->pressed_index < 0) {
            window->events = 0;
            return 1;
        }
        if ((window->items[window->pressed_index].style & 0x200u) == 0 || window->pressed_index != hit_id) {
            window->events = 0;
            return 1;
        }
    }
    if (window->pressed_index != hit_id) {
        if (window->hover_index == hit_id) {
            if (g_gameTime > window->repeat_time || (window->last_events & 0x70u) != 0) {
                window->events = buttons;
                window->repeat_time = g_gameTime + 500u;
            } else {
                window->events = buttons << 4;
            }
        } else {
            window->events = buttons;
            window->hover_index = hit_id;
            window->repeat_time = g_gameTime + 500u;
        }
        if (window->events != 0) {
            window->last_events = window->events;
        }
        return 0;
    }
    if (window->dragging == 0) {
        if (((buttons & MOUSE_RIGHT) != 0 && (item->style & 0x200u) != 0)
            || ((buttons & MOUSE_LEFT) != 0 && (item->style & 0x20000u) != 0)) {
            window->dragging = 0;
        } else {
            window->hover_index = hit_id;
            window->events = buttons;
            window->last_events = 0;
            return 1;
        }
    }
    window->events &= 0xffffdd8fu;
    window->repeat_time = g_gameTime + 500u;
    return 0;
}

/* LIB_ITEM_VALUE: a radio item selects its group, any other value toggles its bits in the target. */
static void ControlValue(LibWindow *window, LibWinItem *item)
{
    if (item->radio_group != 0) {
        Lib_WindowRadioSelect(window, item);
    } else {
        *(u32 *)item->target ^= item->mask;
    }
}

/* LIB_ITEM_BAR_SLIDER: the value follows the drag along the bar, or the mouse move, between the masks of the two
 * step items after it. */
static f32 ControlSlider(LibWindow *window, LibWinItem *item, s32 hit_id, u32 buttons, s32 *event_id)
{
    s32 min_value = (s32)(item + 1)->mask;
    s32 max_value = (s32)(item + 2)->mask;
    u32 *value_ptr = (u32 *)item->target;
    u32 value = *value_ptr;
    f32 return_value = 0.0f;

    if ((buttons & MOUSE_RIGHT) == 0) {
        if (g_libWindowPolling != 0) {
            *event_id = -1;
        }
        return return_value;
    }
    if (window->pressed_index != hit_id) {
        g_mouseMoveX = 0.0f;
    }
    CaptureMouse(window, hit_id);
    if ((item->style & 0x400000u) == 0) {
        s32 steps = Shc_DivS32(4, sh4_ftrc(g_mouseMoveX));

        value = value + item->mask * (u32)steps;
    } else {
        f32 max_float = (f32)(s32)((item + 2)->mask + item->mask);
        f32 progress = BarProgress((f32)min_value, max_float, item->rect[0], g_mouseX, item->rect[2]);

        return_value = progress;
        value = (u32)sh4_ftrc(progress);
    }
    g_mouseMoveX = 0.0f;
    if ((s32)value < min_value) {
        value = (u32)min_value;
    }
    if ((s32)value > max_value) {
        value = (u32)max_value;
    }
    *value_ptr = value;
    return return_value;
}

/* LIB_ITEM_BAR_GAUGE: a float value that moves with the drag or the mouse move, kept between the limits of the two
 * step items after it. */
static f32 ControlGauge(LibWindow *window, LibWinItem *item, s32 hit_id, u32 buttons, s32 *event_id)
{
    f32 *value_ptr = (f32 *)(uintptr_t)item->unknown_30;
    f32 low = ItemExtraF(item + 1);
    f32 high = ItemExtraF(item + 2);
    f32 value = *value_ptr;
    f32 result;
    f32 return_value = 0.0f;

    if ((buttons & MOUSE_RIGHT) == 0) {
        if (g_libWindowPolling != 0) {
            *event_id = -1;
        }
        return return_value;
    }
    if (window->pressed_index != hit_id) {
        g_mouseMoveX = 0.0f;
    }
    CaptureMouse(window, hit_id);
    if ((item->style & 0x400000u) == 0) {
        return_value = 0.25f;
        result = 0.25f * (g_mouseMoveX * ItemExtraF(item)) + value;
    } else {
        result = Math_LerpProgress(low, high + ItemExtraF(item), item->rect[2] - item->rect[0],
                                   g_mouseX - item->rect[0]);
        return_value = result;
    }
    g_mouseMoveX = 0.0f;
    if (low > result) {
        result = low;
    }
    if (result > high) {
        result = high;
    }
    *value_ptr = result;
    return return_value;
}

/* LIB_ITEM_BAR_PROGRESS: a float value moved by the drag or the mouse move, between the first step item's extra and
 * the second's extra plus this item's extra. */
static f32 ControlProgress(LibWindow *window, LibWinItem *item, s32 hit_id)
{
    f32 low = ItemExtraF(item + 1);
    f32 high = ItemExtraF(item + 2) + ItemExtraF(item);
    f32 *value_ptr = (f32 *)(uintptr_t)item->unknown_30;
    f32 value = *value_ptr;
    f32 result = 0.0f;
    f32 return_value = 0.0f;
    u32 style = item->style;

    if (window->pressed_index != hit_id) {
        g_mouseMoveX = 0.0f;
        *MouseMoveYRef() = 0.0f;
    }
    CaptureMouse(window, hit_id);
    if ((style & 0x20u) != 0) {
        if ((style & 0x400000u) != 0) {
            f32 y0 = item->rect[1];

            result = Math_LerpProgress(high, low, item->rect[3] - y0, *MouseYRef() - y0);
            return_value = result;
        } else {
            result = value - (*MouseMoveYRef() * ItemExtraF(item)) * 0.25f;
        }
    } else if ((style & 0x10u) != 0) {
        if ((style & 0x400000u) != 0) {
            f32 y0 = item->rect[1];

            result = Math_LerpProgress(low, high, item->rect[3] - y0, *MouseYRef() - y0);
            return_value = result;
        } else {
            return_value = 0.25f;
            result = 0.25f * (*MouseMoveYRef() * ItemExtraF(item)) + value;
        }
    } else if ((style & 0x8u) != 0) {
        if ((style & 0x400000u) != 0) {
            f32 x0 = item->rect[0];

            result = Math_LerpProgress(high, low, item->rect[2] - x0, g_mouseX - x0);
            return_value = result;
        } else {
            result = value - (g_mouseMoveX * ItemExtraF(item)) * 0.25f;
        }
    } else {
        if ((style & 0x400000u) != 0) {
            f32 x0 = item->rect[0];

            result = Math_LerpProgress(low, high, item->rect[2] - x0, g_mouseX - x0);
            return_value = result;
        } else {
            return_value = 0.25f;
            result = 0.25f * (g_mouseMoveX * ItemExtraF(item)) + value;
        }
    }
    g_mouseMoveX = 0.0f;
    *MouseMoveYRef() = 0.0f;
    if (low > result) {
        result = low;
    }
    if (result > high - ItemExtraF(item)) {
        result = high - ItemExtraF(item);
    }
    *value_ptr = result;
    window->events |= 0x400u;
    return return_value;
}

/* LIB_ITEM_SCROLLBAR: the target moves by the mouse move (or the drag along the bar), between the masks of the two
 * step items after the bar. */
static f32 ControlScrollbar(LibWindow *window, LibWinItem *item, s32 hit_id)
{
    s32 min_value = (s32)(item + 1)->mask;
    s32 max_value = (s32)(item + 2)->mask;
    f32 min_float = (f32)min_value;
    f32 max_float = (f32)(s32)((item + 2)->mask + item->mask);
    u32 *value_ptr = (u32 *)item->target;
    u32 value = *value_ptr;
    u32 style = item->style;
    f32 return_value = 0.0f;
    s32 steps;

    if (window->pressed_index != hit_id) {
        g_mouseMoveX = 0.0f;
        *MouseMoveYRef() = 0.0f;
    }
    CaptureMouse(window, hit_id);
    steps = Shc_DivS32(4, sh4_ftrc(*MouseMoveYRef()));
    if ((style & 0x20u) != 0) {
        if ((style & 0x400000u) != 0) {
            return_value = BarProgress(max_float, min_float, item->rect[1], *MouseYRef(), item->rect[3]);
            value = (u32)sh4_ftrc(return_value);
        } else {
            value = value - item->mask * (u32)steps;
        }
    } else if ((style & 0x10u) != 0) {
        if ((style & 0x400000u) != 0) {
            return_value = BarProgress(min_float, max_float, item->rect[1], *MouseYRef(), item->rect[3]);
            value = (u32)sh4_ftrc(return_value);
        } else {
            value = value + item->mask * (u32)steps;
        }
    } else {
        steps = Shc_DivS32(4, sh4_ftrc(g_mouseMoveX));
        if ((style & 0x8u) != 0) {
            if ((style & 0x400000u) != 0) {
                return_value = BarProgress(max_float, min_float, item->rect[0], g_mouseX, item->rect[2]);
                value = (u32)sh4_ftrc(return_value);
            } else {
                value = value - item->mask * (u32)steps;
            }
        } else {
            if ((style & 0x400000u) != 0) {
                return_value = BarProgress(min_float, max_float, item->rect[0], g_mouseX, item->rect[2]);
                value = (u32)sh4_ftrc(return_value);
            } else {
                value = value + item->mask * (u32)steps;
            }
        }
    }
    g_mouseMoveX = 0.0f;
    *MouseMoveYRef() = 0.0f;
    if ((s32)value < min_value) {
        value = (u32)min_value;
    }
    if ((s32)value > max_value) {
        value = (u32)max_value;
    }
    *value_ptr = value;
    window->events |= 0x400u;
    return return_value;
}

/* LIB_ITEM_LISTBOX: the row under the mouse is selected, or the list is scrolled by the arrow it lies beyond. */
static void ControlListBox(LibWindow *window, LibWinItem *item, s32 hit_id)
{
    LibListView *list = (LibListView *)item->data;
    s32 *count = ListWord(list, 0x0c);
    s32 *selected = ListWord(list, 0x10);
    s32 *top = ListWord(list, 0x18);
    s32 *visible = ListWord(list, 0x1c);
    s32 saved_top = *top;
    s32 saved_selected = *selected;
    s32 row = Lib_ListBoxHitTest(item, g_mouseX, *MouseYRef());

    if (row >= 0) {
        *selected = row;
    } else {
        s32 step = (*ListWord(list, 0x20) > 0) ? *ListWord(list, 0x24) : *visible - 1;

        switch (row) {
        case LIB_LISTBOX_HIT_LEFT:
            if (*selected > 0) {
                *selected -= step;
                if (*selected < 0) {
                    *selected = 0;
                }
                if (*selected < *top) {
                    *top -= step;
                    if (*top < 0) {
                        *top = 0;
                    }
                }
            }
            break;
        case LIB_LISTBOX_HIT_RIGHT:
            if (*selected < *count - 1) {
                *selected += step;
                if (*selected >= *count) {
                    *selected = *count - 1;
                }
                if (*selected >= *top + *visible) {
                    *top += step;
                    if (*top > *count - *visible) {
                        *top = *count - *visible;
                    }
                }
            }
            break;
        case LIB_LISTBOX_HIT_ABOVE:
            if (*top > 0) {
                *top -= 1;
            }
            *selected = *top;
            break;
        case LIB_LISTBOX_HIT_BELOW:
        case LIB_LISTBOX_HIT_NONE:
            if (*top < *count - *visible) {
                *top += 1;
            }
            *selected = *top + *visible - 1;
            break;
        default:
            break;
        }
    }
    if ((item->style & LIB_ITEM_STYLE_FOCUSABLE) != 0) {
        window->focus_id = item->id;
    }
    if (*selected != saved_selected) {
        window->events = (window->events & 0xfffffdffu) | 0x100u;
        CaptureMouse(window, hit_id);
    } else if ((window->events & 0x70u) != 0) {
        if (*selected >= 0 && *selected < *count) {
            window->events |= 0x200u;
        }
    } else {
        window->events &= 0xfffffdffu;
        CaptureMouse(window, hit_id);
    }
    if (*top != saved_top) {
        window->events |= 0x400u;
    }
}

/* Runs the control of the item under the mouse. Returns the float the original leaves in fr0 (only the lerp results
 * and the 0.25 scale write it). */
static f32 ControlItem(LibWindow *window, LibWinItem *item, s32 hit_id, u32 buttons, s32 *event_id)
{
    switch (item->type) {
    case LIB_ITEM_VALUE:
        if ((item->style & LIB_ITEM_STYLE_NO_PRESS) == 0) {
            ControlValue(window, item);
        }
        break;
    case LIB_ITEM_BAR_SLIDER:
        return ControlSlider(window, item, hit_id, buttons, event_id);
    case LIB_ITEM_STEP_DOWN: {
        LibWinItem *found = Lib_WindowFindItemByType(window, item->id, FloatToU32(ItemExtraF(item)));
        u32 *target = (u32 *)item->target;
        u32 value = *target - found->mask;

        if ((s32)value < (s32)item->mask) {
            value = item->mask;
        }
        *target = value;
        break;
    }
    case LIB_ITEM_STEP_UP: {
        LibWinItem *found = Lib_WindowFindItemByType(window, item->id, FloatToU32(ItemExtraF(item)));
        u32 *target = (u32 *)item->target;
        u32 value = *target + found->mask;

        if ((s32)value > (s32)item->mask) {
            value = item->mask;
        }
        *target = value;
        break;
    }
    case LIB_ITEM_BAR_GAUGE:
        return ControlGauge(window, item, hit_id, buttons, event_id);
    case 0x200: {
        LibWinItem *found = Lib_WindowFindItemByType(window, item->id, item->mask);
        f32 *value_ptr = (f32 *)(uintptr_t)item->unknown_30;
        f32 value = *value_ptr - ItemExtraF(found);

        if (ItemExtraF(item) > value) {
            value = ItemExtraF(item);
        }
        *value_ptr = value;
        break;
    }
    case 0x400: {
        LibWinItem *found = Lib_WindowFindItemByType(window, item->id, item->mask);
        f32 *value_ptr = (f32 *)(uintptr_t)item->unknown_30;
        f32 value = *value_ptr + ItemExtraF(found);

        if (value > ItemExtraF(item)) {
            value = ItemExtraF(item);
        }
        *value_ptr = value;
        break;
    }
    case LIB_ITEM_SCROLLBAR:
        return ControlScrollbar(window, item, hit_id);
    case LIB_ITEM_BAR_PROGRESS:
        return ControlProgress(window, item, hit_id);
    case LIB_ITEM_FIELD:
        if (g_libWindowPolling != 0) {
            *event_id = -1;
        }
        break;
    case LIB_ITEM_LISTBOX:
        if (item->data != NULL) {
            ControlListBox(window, item, hit_id);
        }
        break;
    default:
        break;
    }
    return 0.0f;
}

/* Tracks the mouse over a window: finds the item under it, runs that item's control while a button is held, and
 * calls the window's event function. Returns the float the original leaves in fr0. */
f32 Lib_WindowTrackMouse(LibWindow *window)
{
    LibWinItem *item = NULL;
    f32 return_value = 0.0f;
    s32 event_id = -1;
    s32 hit_id;
    u32 buttons;

    if ((window->state & 0x2u) != 0) {
        g_libPressedItem = NULL;
        window->events = 0;
        return return_value;
    }
    if (g_fileDlgPreviewIndex == -1) {
        hit_id = Lib_WindowHitTestItem(window);
    } else {
        if (g_libCaptureWindow != window) {
            return return_value;
        }
        hit_id = g_fileDlgPreviewIndex;
    }
    if (hit_id == LIB_WINDOW_HIT_OUTSIDE) {
        g_libActiveWindow = NULL;
        window->events = 0;
        event_id = LIB_WINDOW_HIT_OUTSIDE;
    }

    buttons = g_mouseButtons;
    if ((buttons & (MOUSE_LEFT | MOUSE_RIGHT)) == 0) {
        g_libMouseHeld = 0;
        g_fileDlgPreviewIndex = -1;
        g_libCaptureWindow = NULL;
        window->events = 0;
        if (window->pressed_index != -1) {
            item = &window->items[window->pressed_index];
            if ((item->style & LIB_ITEM_STYLE_NO_PRESS) == 0 && (item->style & LIB_ITEM_STYLE_PRESSED) != 0) {
                Lib_WinItemSwapColors(item);
                item->style &= 0xfffffffeu;
            }
            if (item->type == LIB_ITEM_LISTBOX) {
                if ((item->style & 0x8000u) == 0) {
                    event_id = item->id;
                } else if (item->data != NULL) {
                    LibListView *list = (LibListView *)item->data;
                    s32 *selected = ListWord(list, 0x10);
                    s32 *anchor = ListWord(list, 0x14);
                    s32 saved_selected = *selected;
                    s32 row = Lib_ListBoxHitTest(item, g_mouseX, *MouseYRef());

                    if (row >= 0) {
                        *selected = row;
                        *anchor = row;
                        event_id = item->id;
                    } else {
                        *selected = *anchor;
                    }
                    if (*selected != saved_selected) {
                        window->events = 0x100u;
                    }
                }
            }
            window->pressed_index = -1;
        }
        if (hit_id >= 0) {
            item = &window->items[hit_id];
            g_libHoverItemId = item->id;
        } else {
            g_libHoverItemId = -1;
        }
    } else if (hit_id >= 0) {
        if (TrackHeldPress(window, hit_id, buttons) != 0) {
            return return_value;
        }
        item = &window->items[hit_id];
        g_libMouseHeld = 1;
        event_id = item->id;
        if ((item->style & 0x200u) != 0) {
            CaptureMouse(window, hit_id);
        }
        return_value = ControlItem(window, item, hit_id, buttons, &event_id);
        if ((item->style & (LIB_ITEM_STYLE_NO_PRESS | LIB_ITEM_STYLE_PRESSED)) == 0) {
            Lib_WinItemSwapColors(item);
            item->style |= LIB_ITEM_STYLE_PRESSED;
        }
        window->pressed_index = hit_id;
    }

    if (event_id != -1) {
        g_libPressedItem = item;
    } else {
        g_libPressedItem = NULL;
    }
    if (g_libWindowPolling == 0 && window->event_fn != NULL) {
        window->event_fn(window, event_id);
    }
    return return_value;
}
