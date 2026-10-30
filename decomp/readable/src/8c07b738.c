#include "game.h"

/* The Y words after g_mouseX and g_mouseMoveX (no globals of their own). */
static f32 *MouseYRef(void)
{
    return (f32 *)((u8 *)&g_mouseX + 4);
}

static f32 *MouseMoveYRef(void)
{
    return (f32 *)((u8 *)&g_mouseMoveX + 4);
}

/* LibWinItem.extra holds an f32 (a limit or a step size) although the struct declares it u32. */
static f32 ItemExtraF(const LibWinItem *item)
{
    return *(const f32 *)&item->extra;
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

/* Makes the window the mouse owner for an item. */
static void CaptureMouse(LibWindow *window, s32 hit_id)
{
    g_libCaptureItemId = hit_id;
    g_libCaptureWindow = window;
}

/* Hover and event state while a button is held over an item. Returns 1 when the press is finished (the caller
 * returns -1), else 0 and the item's control runs. Bit 0x1 of buttons is the left button, 0x2 the right. */
static s32 TrackHeldPress(LibWindow *window, s32 hit_id, u32 buttons)
{
    LibWinItem *item = &window->items[hit_id];

    if (g_libMouseHeld != 0) {
        if (window->pressed_index < 0
            || (window->items[window->pressed_index].style & 0x200u) == 0
            || window->pressed_index != hit_id) {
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
        if (((buttons & 0x2u) != 0 && (item->style & 0x200u) != 0)
            || ((buttons & 0x1u) != 0 && (item->style & 0x20000u) != 0)) {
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
 * step items after it. Only the right button drives it. */
static void ControlSlider(LibWindow *window, LibWinItem *item, s32 hit_id, u32 buttons, s32 *event_id)
{
    s32 min_value = (s32)(item + 1)->mask;
    s32 max_value = (s32)(item + 2)->mask;
    u32 *value_ptr = (u32 *)item->target;
    u32 value = *value_ptr;

    if ((buttons & 0x2u) == 0) {
        if (g_libWindowPolling != 0) {
            *event_id = -1;
        }
        return;
    }
    if (window->pressed_index != hit_id) {
        g_mouseMoveX = 0.0f;
    }
    CaptureMouse(window, hit_id);
    if ((item->style & 0x400000u) == 0) {
        s32 steps = Shc_DivS32(4, sh4_ftrc(g_mouseMoveX));

        value = value + item->mask * (u32)steps;
    } else {
        f32 range_end = (f32)(s32)((item + 2)->mask + item->mask);
        f32 progress = BarProgress((f32)min_value, range_end, item->rect[0], g_mouseX, item->rect[2]);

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
}

/* LIB_ITEM_BAR_GAUGE: a float value that moves with the drag or the mouse move, kept between the limits of the two
 * step items after it. Only the right button drives it. */
static void ControlGauge(LibWindow *window, LibWinItem *item, s32 hit_id, u32 buttons, s32 *event_id)
{
    f32 *value_ptr = (f32 *)(uintptr_t)item->unknown_30;
    f32 low = ItemExtraF(item + 1);
    f32 high = ItemExtraF(item + 2);
    f32 value = *value_ptr;
    f32 result;

    if ((buttons & 0x2u) == 0) {
        if (g_libWindowPolling != 0) {
            *event_id = -1;
        }
        return;
    }
    if (window->pressed_index != hit_id) {
        g_mouseMoveX = 0.0f;
    }
    CaptureMouse(window, hit_id);
    if ((item->style & 0x400000u) == 0) {
        result = sh4_fmac(0.25f, g_mouseMoveX * ItemExtraF(item), value);
    } else {
        result = Math_LerpProgress(low, high +ItemExtraF(item), item->rect[2] - item->rect[0],
                                   g_mouseX - item->rect[0]);
    }
    g_mouseMoveX = 0.0f;
    if (low > result) {
        result = low;
    }
    if (result > high) {
        result = high;
    }
    *value_ptr = result;
}

/* LIB_ITEM_BAR_PROGRESS: a float value moved by the drag or the mouse move, between the first step item's extra and
 * the second's extra plus this item's extra. Runs whichever button is held. */
static void ControlProgress(LibWindow *window, LibWinItem *item, s32 hit_id)
{
    f32 low = ItemExtraF(item + 1);
    f32 high = ItemExtraF(item + 2) + ItemExtraF(item);
    f32 *value_ptr = (f32 *)(uintptr_t)item->unknown_30;
    f32 value = *value_ptr;
    f32 x0 = item->rect[0];
    f32 y0 = item->rect[1];
    f32 result;
    u32 style = item->style;
    f32 limit;

    if (window->pressed_index != hit_id) {
        g_mouseMoveX = 0.0f;
        *MouseMoveYRef() = 0.0f;
    }
    CaptureMouse(window, hit_id);
    if ((style & 0x20u) != 0) {
        if ((style & 0x400000u) != 0) {
            result = Math_LerpProgress(high, low, item->rect[3] - y0, *MouseYRef() - y0);
        } else {
            result = value - (*MouseMoveYRef() * ItemExtraF(item)) * 0.25f;
        }
    } else if ((style & 0x10u) != 0) {
        if ((style & 0x400000u) != 0) {
            result = Math_LerpProgress(low, high, item->rect[3] - y0, *MouseYRef() - y0);
        } else {
            result = sh4_fmac(0.25f, *MouseMoveYRef() * ItemExtraF(item), value);
        }
    } else if ((style & 0x8u) != 0) {
        if ((style & 0x400000u) != 0) {
            result = Math_LerpProgress(high, low, item->rect[2] - x0, g_mouseX - x0);
        } else {
            result = value - (g_mouseMoveX * ItemExtraF(item)) * 0.25f;
        }
    } else {
        if ((style & 0x400000u) != 0) {
            result = Math_LerpProgress(low, high, item->rect[2] - x0, g_mouseX - x0);
        } else {
            result = sh4_fmac(0.25f, g_mouseMoveX * ItemExtraF(item), value);
        }
    }
    g_mouseMoveX = 0.0f;
    *MouseMoveYRef() = 0.0f;
    if (low > result) {
        result = low;
    }
    limit = high - ItemExtraF(item);
    if (result > limit) {
        result = limit;
    }
    *value_ptr = result;
    window->events |= 0x400u;
}

/* LIB_ITEM_SCROLLBAR: the target moves by the mouse move (or the drag along the bar), between the masks of the two
 * step items after the bar. */
static void ControlScrollbar(LibWindow *window, LibWinItem *item, s32 hit_id)
{
    s32 min_value = (s32)(item + 1)->mask;
    s32 max_value = (s32)(item + 2)->mask;
    f32 min_float = (f32)min_value;
    f32 max_float = (f32)(s32)((item + 2)->mask + item->mask);
    u32 *value_ptr = (u32 *)item->target;
    u32 value = *value_ptr;
    u32 style = item->style;
    f32 progress;
    s32 steps;

    if (window->pressed_index != hit_id) {
        g_mouseMoveX = 0.0f;
        *MouseMoveYRef() = 0.0f;
    }
    CaptureMouse(window, hit_id);
    steps = Shc_DivS32(4, sh4_ftrc(*MouseMoveYRef()));
    if ((style & 0x20u) != 0) {
        if ((style & 0x400000u) != 0) {
            progress = BarProgress(max_float, min_float, item->rect[1], *MouseYRef(), item->rect[3]);
            value = (u32)sh4_ftrc(progress);
        } else {
            value = value - item->mask * (u32)steps;
        }
    } else if ((style & 0x10u) != 0) {
        if ((style & 0x400000u) != 0) {
            progress = BarProgress(min_float, max_float, item->rect[1], *MouseYRef(), item->rect[3]);
            value = (u32)sh4_ftrc(progress);
        } else {
            value = value + item->mask * (u32)steps;
        }
    } else {
        steps = Shc_DivS32(4, sh4_ftrc(g_mouseMoveX));
        if ((style & 0x8u) != 0) {
            if ((style & 0x400000u) != 0) {
                progress = BarProgress(max_float, min_float, item->rect[0], g_mouseX, item->rect[2]);
                value = (u32)sh4_ftrc(progress);
            } else {
                value = value - item->mask * (u32)steps;
            }
        } else {
            if ((style & 0x400000u) != 0) {
                progress = BarProgress(min_float, max_float, item->rect[0], g_mouseX, item->rect[2]);
                value = (u32)sh4_ftrc(progress);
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
}

/* LIB_ITEM_LISTBOX: the row under the mouse is selected, or the list is scrolled by the arrow it lies beyond. */
static void ControlListBox(LibWindow *window, LibWinItem *item, s32 hit_id)
{
    LibListView *list = (LibListView *)item->data;
    s32 saved_top = list->first_visible;
    s32 saved_selected = list->selected;
    s32 row = Lib_ListBoxHitTest(item, g_mouseX, *MouseYRef());

    if (row >= 0) {
        list->selected = row;
    } else {
        s32 step = (list->columns > 0) ? list->rows : list->visible_count - 1;

        switch (row) {
        case LIB_LISTBOX_HIT_LEFT:
            if (list->selected > 0) {
                list->selected -= step;
                if (list->selected < 0) {
                    list->selected = 0;
                }
                if (list->selected < list->first_visible) {
                    list->first_visible -= step;
                    if (list->first_visible < 0) {
                        list->first_visible = 0;
                    }
                }
            }
            break;
        case LIB_LISTBOX_HIT_RIGHT:
            if (list->selected < list->count - 1) {
                list->selected += step;
                if (list->selected >= list->count) {
                    list->selected = list->count - 1;
                }
                if (list->selected >= list->first_visible + list->visible_count) {
                    list->first_visible += step;
                    if (list->first_visible > list->count - list->visible_count) {
                        list->first_visible = list->count - list->visible_count;
                    }
                }
            }
            break;
        case LIB_LISTBOX_HIT_ABOVE:
            if (list->first_visible > 0) {
                list->first_visible -= 1;
            }
            list->selected = list->first_visible;
            break;
        case LIB_LISTBOX_HIT_BELOW:
        case LIB_LISTBOX_HIT_NONE:
            if (list->first_visible < list->count - list->visible_count) {
                list->first_visible += 1;
            }
            list->selected = list->first_visible + list->visible_count - 1;
            break;
        default:
            break;
        }
    }
    if ((item->style & LIB_ITEM_STYLE_FOCUSABLE) != 0) {
        window->focus_id = item->id;
    }
    if (list->selected != saved_selected) {
        window->events = (window->events & 0xfffffdffu) | 0x100u;
        CaptureMouse(window, hit_id);
    } else if ((window->events & 0x70u) != 0) {
        if (list->selected >= 0 && list->selected < list->count) {
            window->events |= 0x200u;
        }
    } else {
        window->events &= 0xfffffdffu;
        CaptureMouse(window, hit_id);
    }
    if (list->first_visible != saved_top) {
        window->events |= 0x400u;
    }
}

/* Runs the control of the item under the mouse while a button is held. */
static void ControlItem(LibWindow *window, LibWinItem *item, s32 hit_id, u32 buttons, s32 *event_id)
{
    switch (item->type) {
    case LIB_ITEM_VALUE:
        if ((item->style & LIB_ITEM_STYLE_NO_PRESS) == 0) {
            ControlValue(window, item);
        }
        break;
    case LIB_ITEM_BAR_SLIDER:
        ControlSlider(window, item, hit_id, buttons, event_id);
        break;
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
        ControlGauge(window, item, hit_id, buttons, event_id);
        break;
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
        ControlScrollbar(window, item, hit_id);
        break;
    case LIB_ITEM_BAR_PROGRESS:
        ControlProgress(window, item, hit_id);
        break;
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
}

/* The button was let go: the pressed item is released (a list box may select a row) and the window forgets it.
 * Returns the released item, or NULL when nothing was pressed. */
static LibWinItem *ReleasePressed(LibWindow *window, s32 *event_id)
{
    LibWinItem *item;

    if (window->pressed_index == -1) {
        return NULL;
    }
    item = &window->items[window->pressed_index];
    if ((item->style & LIB_ITEM_STYLE_NO_PRESS) == 0 && (item->style & LIB_ITEM_STYLE_PRESSED) != 0) {
        Lib_WinItemSwapColors(item);
        item->style &= 0xfffffffeu;
    }
    if (item->type == LIB_ITEM_LISTBOX) {
        if ((item->style & 0x8000u) == 0) {
            *event_id = item->id;
        } else if (item->data != NULL) {
            LibListView *list = (LibListView *)item->data;
            s32 saved_selected = list->selected;
            s32 row = Lib_ListBoxHitTest(item, g_mouseX, *MouseYRef());

            if (row >= 0) {
                list->selected = row;
                list->cursor = row;
                *event_id = item->id;
            } else {
                list->selected = list->cursor;
            }
            if (list->selected != saved_selected) {
                window->events = 0x100u;
            }
        }
    }
    window->pressed_index = -1;
    return item;
}

/* Tracks the mouse over a window: finds the item under it, runs that item's control while a button is held, and
 * calls the window's event function. Returns the id of the item the event is for (or -1, or -2 outside). */
s32 Lib_WindowTrackMouse(LibWindow *window)
{
    LibWinItem *item = NULL;
    s32 event_id = -1;
    s32 hit_id;
    u32 buttons;

    if ((window->state & 0x2u) != 0) {
        g_libPressedItem = NULL;
        window->events = 0;
        return -1;
    }
    if (g_libCaptureItemId == -1) {
        hit_id = Lib_WindowHitTestItem(window);
    } else {
        if (g_libCaptureWindow != window) {
            return LIB_WINDOW_HIT_OUTSIDE;
        }
        hit_id = g_libCaptureItemId;
    }
    if (hit_id == LIB_WINDOW_HIT_OUTSIDE) {
        g_libActiveWindow = NULL;
        window->events = 0;
        event_id = LIB_WINDOW_HIT_OUTSIDE;
    }

    buttons = g_mouseButtons;
    if ((buttons & 0x3u) == 0) {
        g_libMouseHeld = 0;
        g_libCaptureItemId = -1;
        g_libCaptureWindow = NULL;
        window->events = 0;
        item = ReleasePressed(window, &event_id);
        if (hit_id >= 0) {
            item = &window->items[hit_id];
            g_libHoverItemId = item->id;
        } else {
            g_libHoverItemId = -1;
        }
    } else if (hit_id >= 0) {
        if (TrackHeldPress(window, hit_id, buttons) != 0) {
            return -1;
        }
        item = &window->items[hit_id];
        g_libMouseHeld = 1;
        event_id = item->id;
        if ((item->style & 0x200u) != 0) {
            CaptureMouse(window, hit_id);
        }
        ControlItem(window, item, hit_id, buttons, &event_id);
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
    return event_id;
}
