#include "game.h"

/* Frees a dialog that could not be built, together with its popup window. */
static void FileDlg_Discard(FileDialog *dlg)
{
    if (dlg->popup != NULL) {
        Mem_FreeAligned(dlg->popup);
    }
    Mem_FreeAligned(dlg);
}

/* Window cells that fit across the screen, at half a glyph per unit. */
static s32 FileDlg_CellsX(void)
{
    return (s32)sh4_ftrc(g_screenWidth / (g_defaultFont.glyph_w * 2.0f));
}

/* Cells down the screen; the screen height is the word after g_screenWidth (not in game.h). */
static s32 FileDlg_CellsY(void)
{
    return (s32)sh4_ftrc(*(f32 *)((u8 *)&g_screenWidth + 4) / (g_defaultFont.glyph_h * 2.0f));
}

/* Builds the file dialog for dlg_id in window: its path and filter strings, the file browser
 * panes, the status line and, when an extension list is given, the popup list. Returns the
 * dialog, or 0 when a part could not be created (the dialog is then freed). */
s32 FileDlg_Build(LibWindow *window, u32 dlg_id, u32 col, s32 row, u32 cols, u32 rows, u32 flags, u32 dir, u32 path, s32 ext_list, s32 options)
{
    FileDialog *dlg;
    LibFileBrowser *browser;
    LibFileBrowser *browser2;
    LibWindow *popup;
    LibWinItem *item;
    LibListView *list;
    const char *name;
    u32 dlg_flags;
    u32 pane_flags;
    u32 list_style;
    s32 has_ext;
    s32 value_col;
    u32 saved_r8;

    saved_r8 = sh4_r(8);

    dlg = FileDlg_Create();
    if (dlg == NULL) {
        sh4_set_r(8, saved_r8);
        return 0;
    }

    dlg_flags = flags | 0x10u;
    has_ext = (ext_list != 0);

    strncpy(dlg->full_path, (const char *)(uintptr_t)path, 0xffu);
    Path_Split(dlg->full_path, g_fileDlgDrive, dlg->dir, NULL, NULL);
    name = Path_GetFileName(dlg->full_path);
    Shc_StrCpyUnaligned(dlg->name, name, 0);
    dlg->id = (s32)dlg_id;

    /* A directory longer than 2 characters loses a trailing backslash. */
    if (strlen(dlg->dir) > 2u) {
        if (dlg->dir[strlen(dlg->dir) - 1u] == '\\') {
            dlg->dir[strlen(dlg->dir) - 1u] = 0;
        }
    }

    if (g_fsUseGdrom == 0) {
        Path_Make(dlg->dir, g_fileDlgDrive, dlg->dir, NULL, NULL);
    }
    FileDlg_BuildPath(dlg);
    Shc_StrCpyUnaligned(dlg->ext_list, (const char *)(uintptr_t)dir, 0);

    dlg->window = window;
    dlg->flags = dlg_flags;

    sh4_set_r(8, 0xffffff57u);
    Lib_WindowAddTextItem(window, 0x70000010, 0, 1, 3, 1, 0x1002u, g_strPathLabel, 0xff7b7bdbu, 0xffffff57u);
    Lib_WindowAddTextField(window, 0x7000000c, 3, 1, 0x1d, 1, 0x80000100u, dlg, 0x100, 0xff7b7bdbu, 0xffffff57u);

    sh4_set_r(8, 0xffffff57u);
    Lib_WindowAddTextItem(window, 0x70000011, 0, 2, 3, 1, 0x20001042u, g_strExtLabel, 0xff7b7bdbu, 0xffffff57u);

    if ((dlg_flags & 0x80u) != 0u) {
        sh4_set_r(8, 0xffffff57u);
        Lib_WindowAddTextItem(window, 0x7000000d, 3, 2, 0x1c - has_ext, 1, 2u, dlg->ext_list, 0xff7b7bdbu, 0xffffff57u);
    } else {
        Lib_WindowAddTextField(window, 0x7000000d, 3, 2, 0x1c - has_ext, 1, 0x80000000u, dlg->ext_list, 0x100, 0xff7b7bdbu, 0xffffff57u);
    }

    if (has_ext) {
        sh4_set_r(8, 0xffffff57u);
        Lib_WindowAddTextItem(window, 0x7000000b, 0x1e, 2, 1, 1, 0x84800020u, g_strFileDlgEmpty, 0xff7b7bdbu, 0xffffff57u);
    }

    /* First file browser. */
    if ((dlg_flags & FILEDLG_SINGLE_PANE) != 0u) {
        pane_flags = 0x17u;
    } else {
        pane_flags = 0x14u;
    }
    browser = Lib_FileBrowserCreate(window, 0x70000008, 0, row, 0x10, 0x12 - row, 0x80114000u, dlg->dir, (const char *)(uintptr_t)dir, pane_flags, 0xff7b7bdbu, 0xff0000ffu);
    dlg->browser = browser;
    if (browser == NULL) {
        FileDlg_Discard(dlg);
        sh4_set_r(8, saved_r8);
        return 0;
    }

    Lib_WindowItemSetValue(window, 0x70000008, (s32)(uintptr_t)dlg);
    dlg->split_cols = 0x10;
    dlg->split_pos = 2.0f;
    dlg->row = row;
    /* Formats the browser's entry count as the pane's status text. */
    sprintf(dlg->status_text, g_strFileCountFmt, browser->item_count);
    Lib_FileBrowserSelectByName(browser, dlg->name);

    /* -1 when no entry is selected yet: select the first one. */
    if (browser->list->selected == -1) {
        Lib_FileBrowserSetSelection(browser, 0);
        name = Lib_FileBrowserGetSelectedName(browser);
        Shc_StrCpyUnaligned(dlg->name, name, 0);
        FileDlg_BuildPath(dlg);
    }

    /* Second file browser, only with two panes. */
    if ((dlg_flags & FILEDLG_SINGLE_PANE) == 0u) {
        pane_flags = 0x13u;
        if ((dlg_flags & 0x20u) != 0u) {
            pane_flags |= 0x20u;
        }
        /* Same height as the first pane: raw reads the stack word that held 0x12 - row. */
        browser2 = Lib_FileBrowserCreate(window, 0x70000009, 0x10, row, 0x10, 0x12 - row, 0x80104000u, dlg->dir, (const char *)(uintptr_t)dir, pane_flags, 0xff7b7bdbu, 0xff0000ffu);
        dlg->browser2 = browser2;
        if (browser2 == NULL) {
            FileDlg_Discard(dlg);
            sh4_set_r(8, saved_r8);
            return 0;
        }
    }

    sh4_set_r(8, 0xffffff57u);
    Lib_WindowAddTextItem(window, 0x7000000f, 0, 0x12, 0x20, 1, 3u, dlg->status_text, 0xff7b7bdbu, 0xffffff57u);

    if ((dlg_flags & 0x40u) == 0u) {
        sh4_set_r(8, 0xffffff57u);
        Lib_WindowAddValueItem(window, 0x7000000e, 0x1f, 2, 1, 1, 0x20000000u, g_strFileDlgLabelS, (u32)(uintptr_t)&browser->flags, 0x20u, 0xff7b7bdbu, 0xffffff57u);
    }

    if ((dlg_flags & 0x100u) != 0u) {
        if (has_ext) {
            value_col = 0x1d;
        } else {
            value_col = 0x1e;
        }
        if ((dlg_flags & 0x40u) == 0u) {
            value_col -= 1;
        }
        sh4_set_r(8, 0xffffff57u);
        Lib_WindowAddValueItem(window, 0x70000012, value_col, 2, 2, 1, 0x20000040u, g_strFileDlgLabelGd, (u32)(uintptr_t)&g_fsUseGdrom, 1u, 0xff7b7bdbu, 0xffffff57u);
        strncpy(dlg->full_path + 0x100, (const char *)(uintptr_t)path, 0xffu);
    }

    if (has_ext) {
        popup = dlg->popup;
        Lib_WindowCreate(popup, 0x1b, 3, 0x8000u, g_strFileDlgEmpty, 0xff000080u, 0xffcfcf27u);

        list_style = 0x80010001u;
        if (options > 4) {
            list_style = 0x80110001u;
        }
        list = Lib_ListBoxCreate(popup, 0x7000000a, 0, 0, 0x1b, 3, list_style, g_strFileDlgEmpty, (void *)(uintptr_t)(u32)ext_list, options, 0xff7b7bdbu, 0xffffff57u);
        dlg->list = list;
        if (list == NULL) {
            FileDlg_Discard(dlg);
            sh4_set_r(8, saved_r8);
            return 0;
        }

        Lib_WindowItemSetValue(popup, 0x7000000a, (s32)(uintptr_t)dlg);
        item = Lib_WindowFindItemByType(popup, 0x7000000a, 0x1000u);
        dlg->list_item = item;
        if (item == NULL) {
            FileDlg_Discard(dlg);
            sh4_set_r(8, saved_r8);
            return 0;
        }

        Lib_WindowSetSizeLimits(popup, 3, 3, FileDlg_CellsX(), FileDlg_CellsY());
        popup->resize_fn = FileDlg_FitBackground;
        FileDlg_PlacePopup(dlg);
        if (g_libCaptureWindow == popup) {
            Lib_WindowReleaseCapture();
        }
        popup->style |= 0x400u;
        g_libWindowsDirty = 1u;
        popup->event_fn = FileDlg_HandleEvent;
        dlg->filters = (char **)(uintptr_t)(u32)ext_list;
    }

    Lib_WindowSetSizeLimits(window, 6, 10, FileDlg_CellsX(), FileDlg_CellsY());
    Lib_WindowSetHandlerStub(NULL, NULL, NULL);
    FileDlg_UpdateSplitter(dlg);
    FileDlg_LayoutGrid(window, (s32)col, row, (s32)cols, (s32)rows);
    Lib_WindowSetFocus(window, 0x70000008);
    window->state |= 1u;
    sh4_set_r(8, saved_r8);
    return (s32)(uintptr_t)dlg;
}
