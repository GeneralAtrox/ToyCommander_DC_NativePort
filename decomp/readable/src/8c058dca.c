#include "game.h"

/* Closes the file dialog's texture preview: releases the preview's texture and strip head, then clears the
 * dialog's split-drag state and the window's flag 0x2. */
void FileDlg_ReleasePreview(LibWindow *window)
{
    StripHead *preview;
    FileDialog *dlg;

    /* The file pane's item value is the dialog. */
    dlg = (FileDialog *)(uintptr_t)(u32)Lib_WindowItemGetValue(window, FILEDLG_PANE_ID);
    if (dlg != NULL) {
        dlg->preview_on = 0;
    }

    preview = g_fileDlgPreview;
    if (preview == NULL || preview == &g_fileDlgSavedHead) {
        return;
    }

    Texture_Release(preview->texture);
    Mem_FreeAligned(g_fileDlgPreview);
    g_fileDlgPreview = NULL;
    StripHead_SetCurrent(&g_fileDlgSavedHead);

    g_fileDlgSplitDrag = 0;
    window->state &= ~0x2u;
}
