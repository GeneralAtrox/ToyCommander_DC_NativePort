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

        if (event == 2u || (event == 1u && (mode & 0x2000u) != 0)) {
            dialog = FileDlg_Get(window);
            if (dialog != NULL) {
                FileDlg_ReleasePreview(window);
                if ((flags & FILEDLG_MUST_EXIST) != 0) {
                    if (File_GetSize(dialog->full_path) != 0) {
                        Shc_StrCpyUnaligned(path, dialog->full_path, 0);
                        result = 1;
                    } else {
                        Shc_StrCpyUnaligned(message, dialog->full_path, 0);
                        strcat(message, g_strNotExist);
                        Lib_MsgBoxShow(message);
                    }
                } else if ((flags & FILEDLG_CONFIRM_OVERWRITE) == 0) {
                    Shc_StrCpyUnaligned(path, dialog->full_path, 0);
                    result = 1;
                } else if (File_GetSize(dialog->full_path) == 0) {
                    Shc_StrCpyUnaligned(path, dialog->full_path, 0);
                    result = 1;
                } else {
                    Shc_StrCpyUnaligned(message, dialog->full_path, 0);
                    strcat(message, g_strAlreadyExists);
                    if (Lib_MsgBoxAsk(message, g_strOverwrite, g_strOops, 0u) == 1) {
                        Shc_StrCpyUnaligned(path, dialog->full_path, 0);
                        result = 1;
                    }
                }
            }
        } else if (event == 3u || event == 0x70000000u) {
            result = 0;
        }

        if (g_frameBeginFn() != 0) {
            Lib_WindowDrawAll();
            g_frameEndFn();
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
