#include "game.h"

/* Opens the file dialog window, runs its event loop until a file is chosen or the loop is left, then closes the
 * window and restores the directory and mouse cursor state. Returns 1 when a file was chosen, 0 otherwise. */
s32 FileDlg_Run(const char *title, const char *dir, char *path, u32 flags, const char *ext_list, u32 options)
{
    u32 caller_state = sh4_r(8);
    s32 saved_cursor = g_mouseCursorOn;
    LibWindow *window = &g_fileDlgWindow;
    char message[0x100] = { 0 };
    FileDialog *dialog;
    s32 result = -1;
    s32 rows_max;
    s32 cols_max;
    f32 scale = 2.0f;
    f32 cell_w;
    f32 cell_h;
    u32 event;
    u32 mode;
    /* The four integer arguments and two float arguments the frame hooks are called with: whatever the
     * dispatch left in the argument registers when it calls them. */
    u32 hook_arg0 = 0;
    u32 hook_arg1 = 0;
    u32 hook_arg2 = 0;
    u32 hook_arg3 = 0;
    f32 hook_fr4 = -32768.0f;
    f32 hook_fr5 = -32768.0f;

    Lib_WindowStackPush();
    Lib_WindowReleaseCapture();
    Fs_PushDir();

    Lib_WindowCreate(window, 0x20, 0x15, 0x142, title, 0xff7b7bdbu, 0xffcfcf27u);
    Lib_WindowMoveTo(window, -32768.0f, -32768.0f);

    FileDlg_Build(window, 1, 0, 1, 0x20, 0x12, flags, (u32)(uintptr_t)dir, (u32)(uintptr_t)path,
                  (s32)(uintptr_t)ext_list, (s32)options);

    Lib_WindowAddTextItem(window, 3, 0x10, 0x13, 0xf, 2, 0x200000c0u, g_strCancel, 0xff7b7bdbu, 0xffffff57u);
    Lib_WindowAddTextItem(window, 2, 0, 0x13, 0x10, 2, 0x200000c0u, g_strOk, 0xffc70000u, 0xffffff57u);

    window->resize_fn = FileDlg_Layout;

    /* The window is sized so that the largest whole number of glyph cells fits the screen. */
    cell_h = g_defaultFont.glyph_h * scale;
    cell_w = g_defaultFont.glyph_w * scale;
    rows_max = (s32)sh4_ftrc(g_screenHeight / cell_h);
    cols_max = (s32)sh4_ftrc(g_screenWidth / cell_w);
    Lib_WindowSetSizeLimits(window, 6, 0xa, cols_max, rows_max);
    Lib_WindowBringToFront(window);

    g_mouseCursorOn = 1;
    sh4_set_r(8, (u32)(uintptr_t)&g_mouseButtons);
    while (g_mouseButtons != 0) {
        App_Idle();
    }

    while (result < 0) {
        App_Idle();
        event = (u32)Lib_WindowPollEvent(NULL);

        mode = 0;
        if (g_libActiveWindow != NULL) {
            mode = g_libActiveWindow->events;
        }

        if (g_exitRequest != 0) {
            sh4_set_r(8, caller_state);
            return 0;
        }

        hook_arg0 = 0;
        hook_arg1 = mode;
        hook_arg2 = (u32)(uintptr_t)&g_exitRequest;
        hook_arg3 = event;

        if (event == 2u || (event == 1u && (mode & 0x2000u) != 0)) {
            hook_arg0 = (u32)(uintptr_t)window;
            dialog = FileDlg_Get(window);
            if (dialog != NULL) {
                FileDlg_ReleasePreview(window);
                if ((flags & FILEDLG_MUST_EXIST) != 0) {
                    hook_arg0 = (u32)(uintptr_t)dialog;
                    if (File_GetSize(dialog->full_path) != 0) {
                        Shc_StrCpyUnaligned(path, dialog->full_path, 0);
                        result = 1;
                    } else {
                        Shc_StrCpyUnaligned(message, dialog->full_path, 0);
                        hook_arg0 = (u32)(uintptr_t)message;
                        strcat(message, g_strNotExist);
                        hook_arg1 = (u32)(uintptr_t)g_strNotExist;
                        Lib_MsgBoxShow(message);
                    }
                } else if ((flags & FILEDLG_CONFIRM_OVERWRITE) == 0) {
                    hook_arg0 = 4u;
                    Shc_StrCpyUnaligned(path, dialog->full_path, 0);
                    result = 1;
                } else if (File_GetSize(dialog->full_path) == 0) {
                    hook_arg0 = (u32)(uintptr_t)dialog;
                    Shc_StrCpyUnaligned(path, dialog->full_path, 0);
                    result = 1;
                } else {
                    s32 ask_result;

                    Shc_StrCpyUnaligned(message, dialog->full_path, 0);
                    hook_arg0 = (u32)(uintptr_t)message;
                    strcat(message, g_strAlreadyExists);
                    hook_arg1 = (u32)(uintptr_t)g_strOverwrite;
                    hook_arg2 = (u32)(uintptr_t)g_strOops;
                    ask_result = Lib_MsgBoxAsk(message, g_strOverwrite, g_strOops, 0u);
                    hook_arg3 = (u32)ask_result;
                    if (ask_result == 1) {
                        Shc_StrCpyUnaligned(path, dialog->full_path, 0);
                        result = 1;
                    }
                }
            }
        } else if (event == 1u) {
            hook_arg0 = 0x2000u;
        } else if (event == 3u || event == 0x70000000u) {
            result = 0;
        }

        if (((s32 (*)(u32, u32, u32, u32, f32, f32))g_frameBeginFn)(hook_arg0, hook_arg1, hook_arg2, hook_arg3,
                                                                     hook_fr4, hook_fr5) != 0) {
            Lib_WindowDrawAll();
            ((s32 (*)(u32, u32, u32, u32, f32, f32))g_frameEndFn)(hook_arg0, hook_arg1, hook_arg2, hook_arg3,
                                                                   hook_fr4, hook_fr5);
        }
    }

    while (g_mouseButtons != 0) {
        App_Idle();
    }
    FileDlg_ReleasePreview(window);
    Lib_WindowDestroy(window);
    Lib_WindowStackPop();
    Fs_PopDir();
    g_mouseCursorOn = saved_cursor;

    sh4_set_r(8, caller_state);
    return result;
}
