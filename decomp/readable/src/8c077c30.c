#include "game.h"

/* Runs a message box window until its close bit is set: pumps the idle and frame hooks, tracks the
 * pressed item and the mouse buttons, then restores the cursor state and the window style. */
void Lib_MsgBoxRun(LibWindow *window)
{
    u32 caller_r8 = sh4_r(8);
    u32 caller_r9 = sh4_r(9);
    u32 caller_r10 = sh4_r(10);
    u32 caller_r11 = sh4_r(11);
    u32 caller_r12 = sh4_r(12);
    u32 caller_r13 = sh4_r(13);
    s32 cursor_was_on = g_mouseCursorOn;
    u32 style_before = window->style;
    LibWindow *win = window;
    LibWindow *active = g_libActiveWindow;
    LibWindow *closed;
    LibWindow *frame_win;
    s32 frame_begin_result;
    LibWinItem *pressed_item = 0;
    u32 press_hold = 1;
    u32 close_mask = LIB_WINDOW_STYLE_CLOSED;
    u32 clear_value = 0;
    u32 idle_fn = (u32)(uintptr_t)App_Idle;

    if (active != 0 && g_libPressedItem != 0) {
        pressed_item = g_libPressedItem;
        sh4_set_r(8, press_hold);
        sh4_set_r(12, (u32)(uintptr_t)win);
        sh4_set_r(13, (u32)(uintptr_t)active);
        Lib_WindowItemSetPressed(active, pressed_item, 0);
        press_hold = sh4_r(8);
        win = (LibWindow *)(uintptr_t)sh4_r(12);
    }

    g_mouseCursorOn = 1;
    if (win == g_libCaptureWindow) {
        sh4_set_r(8, press_hold);
        sh4_set_r(12, (u32)(uintptr_t)win);
        sh4_set_r(13, (u32)(uintptr_t)win);
        Lib_WindowReleaseCapture();
        press_hold = sh4_r(8);
        win = (LibWindow *)(uintptr_t)sh4_r(12);
    }
    win->style &= ~LIB_WINDOW_STYLE_CLOSED;
    g_libWindowsDirty = 1;

    sh4_set_r(8, press_hold);
    sh4_set_r(12, (u32)(uintptr_t)win);
    sh4_set_r(13, (u32)(uintptr_t)win);
    Lib_WindowCenterMouse(win);
    Lib_WindowCancelPress();
    win = (LibWindow *)(uintptr_t)sh4_r(12);
    win->style |= LIB_WINDOW_STYLE_NOTIFY;

    while (g_mouseButtons != 0) {
        sh4_set_r(11, idle_fn);
        sh4_set_r(13, (u32)(uintptr_t)&g_mouseButtons);
        App_Idle();
        idle_fn = sh4_r(11);
        win = (LibWindow *)(uintptr_t)sh4_r(12);
    }

    close_mask = LIB_WINDOW_STYLE_CLOSED;
    clear_value = 0;
    while ((win->style & close_mask) == 0) {
        sh4_set_r(9, close_mask);
        sh4_set_r(10, clear_value);
        sh4_set_r(11, idle_fn);
        sh4_set_r(13, (u32)(uintptr_t)&g_mouseButtons);
        App_Idle();
        press_hold = sh4_r(8);
        clear_value = sh4_r(10);
        win = (LibWindow *)(uintptr_t)sh4_r(12);
        if (press_hold != 0) {
            if (g_mouseButtons != 0) {
                g_mouseButtons = clear_value;
            } else {
                press_hold = clear_value;
            }
        }

        sh4_set_r(8, press_hold);
        Lib_WindowBringToFront(win);
        win = (LibWindow *)(uintptr_t)sh4_r(12);
        Lib_WindowPollEvent(win);

        frame_win = win;
        frame_begin_result = ((s32 (*)(LibWindow *, LibWinItem *, u32))g_frameBeginFn)(frame_win, pressed_item, 0);
        close_mask = sh4_r(9);
        clear_value = sh4_r(10);
        idle_fn = sh4_r(11);
        win = (LibWindow *)(uintptr_t)sh4_r(12);
        if (frame_begin_result != 0) {
            Lib_WindowDrawAll();
            ((void (*)(LibWindow *, LibWinItem *, u32))g_frameEndFn)(frame_win, pressed_item, 0);
            close_mask = sh4_r(9);
            clear_value = sh4_r(10);
            idle_fn = sh4_r(11);
            win = (LibWindow *)(uintptr_t)sh4_r(12);
        }
    }

    closed = win;
    if (win == g_libCaptureWindow) {
        sh4_set_r(9, close_mask);
        sh4_set_r(10, (u32)(uintptr_t)closed);
        sh4_set_r(11, idle_fn);
        sh4_set_r(13, (u32)(uintptr_t)&g_mouseButtons);
        Lib_WindowReleaseCapture();
        close_mask = sh4_r(9);
        closed = (LibWindow *)(uintptr_t)sh4_r(10);
        idle_fn = sh4_r(11);
        win = (LibWindow *)(uintptr_t)sh4_r(12);
    }
    closed->style |= close_mask;
    g_libWindowsDirty = 1;

    while (g_mouseButtons != 0) {
        sh4_set_r(9, close_mask);
        sh4_set_r(10, (u32)(uintptr_t)closed);
        sh4_set_r(11, idle_fn);
        sh4_set_r(13, (u32)(uintptr_t)&g_mouseButtons);
        App_Idle();
        close_mask = sh4_r(9);
        closed = (LibWindow *)(uintptr_t)sh4_r(10);
        idle_fn = sh4_r(11);
        win = (LibWindow *)(uintptr_t)sh4_r(12);
    }

    g_mouseCursorOn = cursor_was_on;
    win->style = style_before;

    sh4_set_r(8, caller_r8);
    sh4_set_r(9, caller_r9);
    sh4_set_r(10, caller_r10);
    sh4_set_r(11, caller_r11);
    sh4_set_r(12, caller_r12);
    sh4_set_r(13, caller_r13);
}
