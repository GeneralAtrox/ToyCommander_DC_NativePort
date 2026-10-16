#include "game.h"

/* Control: clears word 0x5ac of the item's value instead of 0x5a8. */
void FileDlg_ReleasePreview(u8 *window)
{
    s32 item_value;
    u8 *preview;

    item_value = Lib_WindowItemGetValue(window, 0x70000008);
    if (item_value != 0) {
        *(u32 *)((u8 *)(uintptr_t)(u32)item_value + 0x5ac) = 0;
    }
    preview = g_fileDlgPreview;
    if (preview == NULL || preview == g_fileDlgSavedHead) {
        return;
    }
    Texture_Release(*(void **)(preview + 0x24));
    Mem_FreeAligned(g_fileDlgPreview);
    g_fileDlgPreview = NULL;
    StripHead_SetCurrent(g_fileDlgSavedHead);
    g_fileDlgSplitDrag = 0;
    *(u32 *)(window + 0x60) &= ~0x2u;
}
