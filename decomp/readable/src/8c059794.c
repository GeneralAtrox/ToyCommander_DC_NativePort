#include "game.h"

/* True when the mouse lies inside the splitter rectangle (split_rect: x0, y0, x1, y1). */
static u32 FileDlg_MouseOverSplit(const FileDialog *dlg)
{
    if (dlg->split_rect[0] > g_mouseX) {
        return 0;
    }
    if (g_mouseX > dlg->split_rect[2]) {
        return 0;
    }
    if (dlg->split_rect[1] > g_mouseY) {
        return 0;
    }
    if (g_mouseY > dlg->split_rect[3]) {
        return 0;
    }
    return 1;
}

/* Points g_fileDlgPreview at a new preview head and loads the skin texture into it. */
static void FileDlg_LoadPreview(void)
{
    if (g_fileDlgPreview != NULL) {
        return;
    }
    g_fileDlgPreview = Mem_AllocAligned(sizeof(StripHead));
    if (g_fileDlgPreview == NULL) {
        g_fileDlgPreview = &g_fileDlgSavedHead;
        return;
    }
    g_texImageInMemory = 1;
    sh4_set_r(8, 1);
    if (StripHead_LoadTexture((const char *)g_libWindowSkin0Pvr, g_fileDlgPreview) != 0) {
        StripHead_Use(g_fileDlgPreview, 3, 0.0f, 0.0f);
    } else {
        Mem_FreeAligned(g_fileDlgPreview);
        g_fileDlgPreview = &g_fileDlgSavedHead;
    }
    g_texImageInMemory = 0;
}

/* Window procedure of the file dialog: closes its popup when another window is clicked, runs the splitter
 * drag and the preview, and handles the dialog's item events. Returns the item id (or -1 when the splitter
 * took the event). */
s32 FileDlg_WindowProc(LibWindow *window, s32 item_id)
{
    FileDialog *dlg;
    LibWindow *closing;
    char path_copy[PATH_MAX_LEN];
    u32 events;
    u32 saved_arg;
    u32 entry_r8 = sh4_r(8);
    s32 result = item_id;

    if (window != NULL) {
        events = window->events;
    } else if (g_libActiveWindow != NULL) {
        events = g_libActiveWindow->events;
    } else {
        events = 0;
    }

    dlg = (FileDialog *)(uintptr_t)(u32)Lib_WindowItemGetValue(window, (s32)FILEDLG_PANE_ID);
    if (dlg != NULL) {
        LibWindow *popup = dlg->popup;

        if (popup != NULL && !(popup->style & LIB_WINDOW_STYLE_CLOSED) && result >= 0
            && popup != g_libActiveWindow && result != 0x7000000b) {
            if (popup == g_libCaptureWindow) {
                Lib_WindowReleaseCapture();
            }
            popup->style |= LIB_WINDOW_STYLE_CLOSED;
            g_libWindowsDirty = 1;
        }

        if (result >= 0x70000013 && result < 0x7000002d) {
            Lib_WindowItemSetColors(window, result, 0xff9f9f9fu, 0xffc70000u);
        }

        /* Shc_StrCpyUnaligned also takes the value left in r4 by the splitter code (the drag flag, or the
         * split column when it was computed). */
        saved_arg = g_fileDlgSplitDrag;
        if (dlg->preview_on != 0 || (result < 0 && g_libCaptureItemId == -1
                && !(dlg->flags & FILEDLG_SINGLE_PANE) && FileDlg_MouseOverSplit(dlg))) {
            if (g_fileDlgSplitDrag == 0) {
                window->state |= 0x2u;
                StripHead_GetCurrent(&g_fileDlgSavedHead);
                FileDlg_LoadPreview();
                StripHead_SetCurrent(g_fileDlgPreview);
                g_fileDlgSplitDrag = 1;
            }
            if ((g_mouseButtons & (MOUSE_LEFT | MOUSE_RIGHT)) == 0) {
                dlg->preview_on = 0;
            } else {
                dlg->preview_on = 1;
                g_libCaptureItemId = -2;
                if (g_fileDlgPrevButtons != 0) {
                    f32 offset = g_mouseX - window->rect[0];
                    s32 split_col = (s32)sh4_ftrc(offset / (g_defaultFont.glyph_w * 2.0f));

                    saved_arg = (u32)split_col;
                    if (split_col != dlg->split_cols) {
                        dlg->split_cols = split_col;
                        if (split_col != 0) {
                            dlg->split_pos = (f32)window->cols / (f32)split_col;
                        } else {
                            dlg->split_pos = 1.0f;
                        }
                        FileDlg_SetPaneRect(dlg, dlg->col, dlg->cols, dlg->rows);
                    }
                }
                g_mouseMoveX = 0.0f;
            }
            result = -1;
        } else if (g_fileDlgSplitDrag != 0) {
            window->state &= ~0x2u;
            StripHead_SetCurrent(&g_fileDlgSavedHead);
            g_libCaptureItemId = -1;
            g_fileDlgSplitDrag = 0;
        }

        g_fileDlgPrevButtons = g_mouseButtons & (MOUSE_LEFT | MOUSE_RIGHT);
        if (events & LIB_WINDOW_EVENT_LIST_REFILLED) {
            FileDlg_Refresh(dlg);
        }

        if (result == (s32)FILEDLG_PANE_ID) {
            dlg->focus_id = FILEDLG_PANE_ID;
            FileDlg_SwapFocus(dlg);
            if (events & LIB_WINDOW_EVENT_BROWSER_SELECT) {
                LibFileBrowser *browser = dlg->browser;

                if (browser->list->selected < browser->entry_count) {
                    const char *selected = Lib_FileBrowserGetSelectedName(dlg->browser);

                    if (selected != NULL) {
                        Shc_StrCpyUnaligned(dlg->name, selected, (u32)(uintptr_t)selected);
                        FileDlg_BuildPath(dlg);
                    }
                }
            }
        }

        if (result == (s32)FILEDLG_PANE2_ID) {
            if (dlg->focus_id != FILEDLG_PANE2_ID) {
                dlg->focus_id = FILEDLG_PANE2_ID;
                FileDlg_SwapFocus(dlg);
            }
        }

        if (result == 0x70000012) {
            Shc_StrCpyUnaligned(path_copy, dlg->full_path + 0x100, saved_arg);
            Shc_StrCpyUnaligned(dlg->full_path + 0x100, dlg->full_path, saved_arg);
            Shc_StrCpyUnaligned(dlg->full_path, path_copy, saved_arg);
        }
        if (result == 0x70000012 || result == 0x7000000c) {
            const char *file_name = Path_GetFileName(dlg->full_path);

            Shc_StrCpyUnaligned(dlg->name, file_name, saved_arg);
            FileDlg_EnterDir(dlg);
            events |= LIB_WINDOW_EVENT_LIST_REFILLED | LIB_WINDOW_EVENT_BROWSER_SELECT;
        }

        if (result == 0x7000000e) {
            if (dlg->browser2 != NULL) {
                dlg->browser2->dir[0] = g_strFileDlgEmpty[0];
            }
            FileDlg_Refresh(dlg);
        } else if (result == 0x7000000d) {
            FileDlg_Refresh(dlg);
        }

        if (result == 0x7000000b) {
            closing = dlg->popup;
            if (closing == g_libCaptureWindow) {
                Lib_WindowReleaseCapture();
            }
            closing->style &= ~(u32)LIB_WINDOW_STYLE_CLOSED;
            g_libWindowsDirty = 1;
            g_libActiveWindow = dlg->popup;
            Lib_WindowBringToFront(dlg->popup);
            Lib_WindowSetFocus(dlg->popup, 0x7000000a);
            while (g_mouseButtons != 0) {
                App_Idle();
            }
        }

        /* The dialog's own items answer with the dialog id and make the window active. */
        if (result >= 0x70000008 && result <= 0x7000003a) {
            result = dlg->id;
        }
        if (result == dlg->id) {
            g_libActiveWindow = window;
        }
    }

    window->events = events;
    sh4_set_r(8, entry_r8);
    return result;
}
