#include "game.h"

/* One pass of the window system: picks the window and item under the mouse, runs the
 * drag, resize, close and click handling, then calls the active window's event handler. */
s32 Lib_WindowPollEvent(LibWindow *window)
{
    LibWindow *list = window;
    LibWindow *active;
    LibWindow *resizeWindow;
    LibWindow *dragWindow;
    u8 cursorMode;
    u8 prevCursorMode;
    s32 eventId;
    f32 fx;
    f32 fy;
    /* The event handler is called with the argument registers the code above leaves set. */
    u32 handlerArg2;
    u32 handlerArg3 = 0u;
    f32 handlerFloat0 = 0.0f;
    f32 handlerFloat1 = 0.0f;

    if (list == 0) {
        list = g_libWindowList;
    }
    g_libWindowPolling = 1;
    cursorMode = g_libWindowCursorMode;
    resizeWindow = g_libResizeWindow;

    if (cursorMode == 1u || cursorMode == 2u || cursorMode == 3u) {
        if (resizeWindow != 0) {
            g_libActiveWindow = resizeWindow;
            g_libPressedItemId = LIB_WINDOW_HIT_NONE;
        } else {
            s32 y = sh4_ftrc(g_mouseY);
            s32 x = sh4_ftrc(g_mouseX);
            LibWindow *hit = Lib_WindowFindAt(g_libWindowList, x, y);

            g_libActiveWindow = hit;
            if (hit == 0) {
                g_libPressedItemId = LIB_WINDOW_HIT_OUTSIDE;
            } else {
                g_libPressedItemId = LIB_WINDOW_HIT_NONE;
            }
        }
    } else {
        g_libPressedItemId = Lib_WindowsHandleInput(list);
    }

    active = g_libActiveWindow;
    if ((g_mouseButtons & (MOUSE_LEFT | MOUSE_RIGHT)) != 0u) {
        if (g_libPressedItemId > LIB_WINDOW_HIT_OUTSIDE) {
            if (g_libWindowTop != active) {
                Lib_WindowBringToFront(active);
            }
        } else {
            g_libWindowTop = 0;
        }
    }

    eventId = g_libPressedItemId;
    prevCursorMode = g_libWindowCursorMode;
    active = g_libActiveWindow;
    resizeWindow = g_libResizeWindow;
    handlerArg2 = (u32)(uintptr_t)resizeWindow;

    if (eventId == LIB_WINDOW_ID_TITLE) {
        LibWinItem *item = Lib_WindowFindItem(active, LIB_WINDOW_ID_TITLE);

        if (item != 0) {
            item->style &= ~(u32)LIB_ITEM_STYLE_PRESSED;
        }
        if (g_libCaptureWindow == g_libActiveWindow) {
            g_libCaptureItemId = -1;
            g_libCaptureWindow = 0;
        }
        g_libActiveWindow->style |= LIB_WINDOW_STYLE_CLOSED;
        g_libWindowsDirty = 1u;
        while (g_mouseButtons != 0u) {
            App_Idle();
        }
    }
    else if (eventId == LIB_WINDOW_ID_CLIENT) {
        if (g_libDragWindow != active) {
            LibWindow *dragged;

            Lib_WindowBringToFront(active);
            g_libDragWindow = g_libActiveWindow;
            dragged = g_libActiveWindow;
            if ((dragged->style & LIB_WINDOW_STYLE_RIGHT) == 0u) {
                g_libDragOffsetX = g_mouseX - dragged->rect[0];
            } else {
                g_libDragOffsetX = g_mouseX - dragged->rect[2];
            }
            if ((dragged->style & LIB_WINDOW_STYLE_BOTTOM) == 0u) {
                g_libDragOffsetY = g_mouseY - dragged->rect[1];
            } else {
                g_libDragOffsetY = g_mouseY - dragged->rect[3];
            }
        }
    }
    else if (eventId == LIB_WINDOW_ID_GRIP) {
        if (resizeWindow != active) {
            Lib_WindowBringToFront(active);
            g_libResizeWindow = g_libActiveWindow;
            g_libWindowCursorMode = LIB_WINDOW_CURSOR_RESIZE;
        }
    }
    else if (eventId == 0x70000002) {
        App_Exit(0);
    }
    else if (eventId == LIB_WINDOW_ID_CLOSE) {
        LibWinItem *pressed;

        Lib_WindowMinimize(active);
        pressed = g_libPressedItem;
        pressed->style &= ~(u32)LIB_ITEM_STYLE_PRESSED;
    }
    else if (eventId == 0x70000004) {
        Lib_WindowRestore(active);
    }
    else if (eventId == LIB_WINDOW_ID_6) {
        Lib_WindowMaximize(active);
    }
    else if (eventId == LIB_WINDOW_ID_MAXIMIZE) {
        Lib_WindowUnmaximize(active);
    }
    else {
        /* Pointer near a window edge: pick the resize cursor for it. */
        if (resizeWindow == 0 && g_libMouseHeld == 0 && g_libCaptureItemId == -1) {
            if (active != 0 && (active->style & LIB_WINDOW_STYLE_SKIN) != 0u) {
                const f32 threshold = 5.0f;
                f32 dx = active->rect[2] - g_mouseX;
                f32 dy = active->rect[3] - g_mouseY;
                u8 xEdge = (u8)((dx > threshold) ? 0u : 1u);
                u8 yEdge = (u8)((dy > threshold) ? 0u : 2u);
                u8 edgeMode = (u8)(xEdge | yEdge);

                handlerFloat0 = threshold;
                if (edgeMode != prevCursorMode) {
                    if (prevCursorMode == 0u) {
                        StripHead_GetCurrent(&g_libWindowCursorHead);
                    }
                    g_libWindowCursorMode = edgeMode;
                    if (g_libWindowCursorMode != 0u) {
                        StripHead_SetCurrent(&g_libWindowSkinHeads[g_libWindowCursorMode - 1u]);
                    } else {
                        StripHead_SetCurrent(&g_libWindowCursorHead);
                    }
                }
                if (g_libWindowCursorMode != 0u && (g_mouseButtons & (MOUSE_LEFT | MOUSE_RIGHT)) != 0u) {
                    Lib_WindowBringToFront(g_libActiveWindow);
                    g_libResizeWindow = g_libActiveWindow;
                }
            } else if (prevCursorMode != 0u) {
                StripHead_SetCurrent(&g_libWindowCursorHead);
                g_libWindowCursorMode = 0u;
            }
        }
    }

    /* Drag the moved window, or grow/shrink the resized one, while the buttons are held. */
    dragWindow = g_libDragWindow;
    fx = g_mouseX;
    fy = g_mouseY;
    if (dragWindow != 0) {
        if ((g_mouseButtons & (MOUSE_LEFT | MOUSE_RIGHT)) != 0u) {
            f32 moveX = fx - g_libDragOffsetX;
            f32 moveY = fy - g_libDragOffsetY;

            handlerFloat0 = moveX;
            handlerFloat1 = moveY;
            Lib_WindowMoveTo(dragWindow, moveX, moveY);
        } else {
            g_libDragWindow = 0;
        }
    } else {
        resizeWindow = g_libResizeWindow;
        if (resizeWindow != 0) {
            if ((g_mouseButtons & (MOUSE_LEFT | MOUSE_RIGHT)) == 0u) {
                g_libResizeWindow = 0;
                if (g_libWindowCursorMode == LIB_WINDOW_CURSOR_RESIZE) {
                    g_libWindowCursorMode = LIB_WINDOW_CURSOR_NORMAL;
                }
            } else {
                const f32 resizeBias = -4.0f;
                f32 cellW = g_defaultFont.glyph_w * (f32)LIB_WINDOW_CELL_SCALE;
                f32 cellH = g_defaultFont.glyph_h * (f32)LIB_WINDOW_CELL_SCALE;
                u8 mode = g_libWindowCursorMode;
                s32 cols;
                s32 rows;

                handlerFloat0 = resizeBias;
                handlerFloat1 = cellH;
                if (mode == 1u) {
                    f32 t = fx - resizeWindow->rect[0];

                    t = t + resizeBias;
                    t = t / cellW;
                    cols = sh4_ftrc(t) + 1;
                    rows = resizeWindow->rows;
                } else if (mode == 2u) {
                    f32 t = fy - resizeWindow->rect[1];

                    t = t + resizeBias;
                    t = t / cellH;
                    rows = sh4_ftrc(t) + 1;
                    cols = resizeWindow->cols;
                } else {
                    f32 tx = fx - resizeWindow->rect[0];
                    f32 ty = fy - resizeWindow->rect[1];

                    tx = tx + resizeBias;
                    tx = tx / cellW;
                    ty = ty + resizeBias;
                    ty = ty / cellH;
                    cols = sh4_ftrc(tx) + 1;
                    rows = sh4_ftrc(ty) + 1;
                }
                handlerArg2 = (u32)rows;
                if (cols != resizeWindow->cols || rows != resizeWindow->rows) {
                    handlerArg3 = 1u;
                    Lib_WindowResize(resizeWindow, cols, rows, 1);
                }
            }
        }
    }

    active = g_libActiveWindow;
    if (active != 0 && active->event_fn != 0) {
        ((void (*)(LibWindow *, s32, u32, u32, f32, f32))active->event_fn)(
            active, g_libPressedItemId, handlerArg2, handlerArg3, handlerFloat0, handlerFloat1);
    }

    g_libWindowPolling = 0;
    if (g_libWindowsDirty != 0u) {
        Lib_WindowsUpdateVisibility(list);
        g_libWindowsDirty = 0u;
    }
    return g_libPressedItemId;
}
