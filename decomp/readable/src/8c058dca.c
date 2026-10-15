#include "game.h"

/* Closes the file dialog's texture preview: releases the preview's texture and strip head, then clears the
 * dialog's split-drag state and the window's flag 0x2. */
void FileDlg_ReleasePreview(LibWindow *window)
{
    StripHead *preview;
    s32 item_value;

    /* The item's value is a pointer to a record whose word 0x5a8 is cleared when it is set. */
    item_value = Lib_WindowItemGetValue(window, FILEDLG_PANE_ID);
    if (item_value != 0) {
        *(u32 *)((u8 *)(uintptr_t)(u32)item_value + 0x5a8) = 0;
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
