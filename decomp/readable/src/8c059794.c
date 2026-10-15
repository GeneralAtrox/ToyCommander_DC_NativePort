#include "game.h"

/* True when the mouse is inside the dialog's split rect (left, top, right, bottom). */
static s32 mouse_in_split_rect(const FileDialog *dlg)
{
    f32 mouse_x = g_mouseX;
    f32 mouse_y = g_mouseY;

    if (dlg->split_rect[0] > mouse_x) {
        return 0;
    }
    if (mouse_x > dlg->split_rect[2]) {
        return 0;
    }
    if (dlg->split_rect[1] > mouse_y) {
        return 0;
    }
    if (mouse_y > dlg->split_rect[3]) {
        return 0;
    }
    return 1;
}

/* Starts a preview drag: marks the window and makes the preview strip head (or uses the saved head). */
static void preview_begin(LibWindow *window)
{
    window->state |= 0x2u;
    StripHead_GetCurrent(&g_fileDlgSavedHead);
    if (g_fileDlgPreview == NULL) {
        g_fileDlgPreview = (StripHead *)Mem_AllocAligned(0x38u);
        if (g_fileDlgPreview != NULL) {
            g_texImageInMemory = 1u;
            sh4_set_r(8, 1u);
            if (StripHead_LoadTexture((const char *)g_fileDlgPreviewPvr, g_fileDlgPreview) == 0) {
                Mem_FreeAligned(g_fileDlgPreview);
                g_fileDlgPreview = &g_fileDlgSavedHead;
            } else {
                StripHead_Use(g_fileDlgPreview, 3u, 0.0f, 0.0f);
            }
            g_texImageInMemory = 0u;
        } else {
            g_fileDlgPreview = &g_fileDlgSavedHead;
        }
    }
    (void)StripHead_SetCurrent(g_fileDlgPreview);
}

/* Ends a preview drag: unmarks the window and restores the saved strip head. */
static void preview_end(LibWindow *window)
{
    window->state &= ~0x2u;
    (void)StripHead_SetCurrent(&g_fileDlgSavedHead);
}

/* While the button is held, the split column follows the mouse. */
static void preview_split(FileDialog *dlg, LibWindow *window)
{
    f32 cell_pair = g_defaultFont.glyph_w * 2.0f;
    f32 offset = g_mouseX - window->rect[0];
    s32 col_index = (s32)sh4_ftrc(offset / cell_pair);
    f32 split_pos;

    if (col_index == dlg->split_cols) {
        return;
    }
    dlg->split_cols = col_index;
    if (col_index != 0) {
        split_pos = (f32)window->cols / (f32)col_index;
    } else {
        split_pos = 1.0f;
    }
    dlg->split_pos = split_pos;
    FileDlg_SetPaneRect(dlg, dlg->col, dlg->cols, dlg->rows);
}

/* Swaps the two paths in the path buffer (the second one starts at offset 0x100). */
static void swap_path_halves(FileDialog *dlg)
{
    char swap[0x100];

    Shc_StrCpyUnaligned(swap, &dlg->full_path[0x100], 0u);
    Shc_StrCpyUnaligned(&dlg->full_path[0x100], dlg->full_path, 0u);
    Shc_StrCpyUnaligned(dlg->full_path, swap, 0u);
}

/* Sets the dialog's name to the file name of its path, then enters the directory. */
static void pick_file_name(FileDialog *dlg)
{
    const char *file_name = Path_GetFileName(dlg->full_path);

    Shc_StrCpyUnaligned(dlg->name, file_name, 0u);
    FileDlg_EnterDir(dlg);
}

/* Takes the browser's selected entry as the name, when the browser's current index is in range. */
static void take_selected_name(FileDialog *dlg)
{
    LibFileBrowser *browser = (LibFileBrowser *)dlg->browser;
    u8 *list = (u8 *)browser->list;
    s32 count = *(s32 *)((u8 *)browser + 0x20c);
    s32 index = *(s32 *)(list + 0x10);
    const char *name;

    if (index >= count) {
        return;
    }
    name = Lib_FileBrowserGetSelectedName(browser);
    if (name == NULL) {
        return;
    }
    Shc_StrCpyUnaligned(dlg->name, name, 0u);
    FileDlg_BuildPath(dlg);
}

/* Window message for the file dialog: applies item_id to the dialog's popup, preview drag and panes.
 * Returns the item id to report, which is -1 when the preview drag consumed the event. */
s32 FileDlg_WindowProc(LibWindow *window, s32 item_id)
{
    LibWindow *active = g_libActiveWindow;
    FileDialog *dlg;
    LibWindow *popup;
    u32 flags;
    u32 dragging;

    if (window != NULL) {
        flags = window->events;
    } else if (active != NULL) {
        flags = active->events;
    } else {
        flags = 0u;
    }

    dlg = (FileDialog *)(uintptr_t)Lib_WindowItemGetValue(window, (s32)FILEDLG_PANE_ID);
    if (dlg == NULL) {
        window->events = flags;
        return item_id;
    }

    /* A popup that is not yet the active one gets the 0x400 style and stops holding the capture. */
    popup = dlg->popup;
    if (popup != NULL && (popup->style & 0x400u) == 0u && item_id >= 0 &&
        popup != g_libActiveWindow && item_id != 0x7000000b) {
        if (popup == g_libCaptureWindow) {
            Lib_WindowReleaseCapture();
        }
        popup->style |= 0x400u;
        g_libWindowsDirty = 1u;
    }

    if (item_id >= 0x70000013 && item_id < 0x7000002d) {
        Lib_WindowItemSetColors(window, item_id, 0xff9f9f9fu, 0xffc70000u);
    }

    dragging = g_fileDlgSplitDrag;
    if (dlg->preview_on != 0u ||
        (item_id < 0 && g_fileDlgPreviewIndex == -1 && (dlg->flags & FILEDLG_SINGLE_PANE) == 0u &&
         mouse_in_split_rect(dlg))) {
        if (dragging == 0u) {
            preview_begin(window);
            g_fileDlgSplitDrag = 1u;
        }
        if ((g_mouseButtons & (MOUSE_LEFT | MOUSE_RIGHT)) != 0u) {
            dlg->preview_on = 1u;
            g_fileDlgPreviewIndex = -2;
            if (g_fileDlgPrevButtons != 0u) {
                preview_split(dlg, window);
            }
            g_mouseMoveX = 0.0f;
        } else {
            dlg->preview_on = 0u;
        }
        item_id = -1;
    } else if (dragging != 0u) {
        preview_end(window);
        g_fileDlgPreviewIndex = -1;
        g_fileDlgSplitDrag = 0u;
    }

    g_fileDlgPrevButtons = g_mouseButtons & (MOUSE_LEFT | MOUSE_RIGHT);
    if ((flags & 0x800u) != 0u) {
        FileDlg_Refresh(dlg);
    }

    switch ((u32)item_id) {
    case FILEDLG_PANE_ID:
        dlg->focus_id = FILEDLG_PANE_ID;
        FileDlg_SwapFocus(dlg);
        if ((flags & 0x1000u) != 0u) {
            take_selected_name(dlg);
        }
        break;
    case FILEDLG_PANE2_ID:
        if (dlg->focus_id != FILEDLG_PANE2_ID) {
            dlg->focus_id = FILEDLG_PANE2_ID;
            FileDlg_SwapFocus(dlg);
        }
        break;
    case 0x70000012u:
        swap_path_halves(dlg);
        pick_file_name(dlg);
        flags |= 0x1800u;
        break;
    case 0x7000000cu:
        pick_file_name(dlg);
        flags |= 0x1800u;
        break;
    case 0x7000000eu:
        if (dlg->browser2 != NULL) {
            *(u8 *)dlg->browser2 = (u8)g_strFileDlgEmpty[0];
        }
        FileDlg_Refresh(dlg);
        break;
    case 0x7000000du:
        FileDlg_Refresh(dlg);
        break;
    case 0x7000000bu:
        popup = dlg->popup;
        if (popup == g_libCaptureWindow) {
            Lib_WindowReleaseCapture();
        }
        popup->style &= ~0x400u;
        g_libWindowsDirty = 1u;
        g_libActiveWindow = popup;
        Lib_WindowBringToFront(popup);
        Lib_WindowSetFocus(popup, 0x7000000a);
        while (g_mouseButtons != 0u) {
            (void)App_Idle();
        }
        break;
    default:
        break;
    }

    /* Items in the dialog's id range report the dialog's own id. */
    if (item_id >= 0x70000008 && item_id <= 0x7000003a) {
        item_id = dlg->id;
    }
    if (item_id == dlg->id) {
        g_libActiveWindow = window;
    }
    window->events = flags;
    return item_id;
}
