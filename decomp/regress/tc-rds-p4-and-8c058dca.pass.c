#include "game.h"

/* Closes the file dialog's texture preview: clears word 0x5a8 of the window item's value, releases the preview's
 * texture and strip head, then clears the split-drag state and the window's flag 0x2. MSVC /O1 compiles the store
 * of 0 as `and dword ptr [eax+0x5a8], 0`; where a vector's item value is a P4 address (the operand-cache array,
 * logged by rd_p4.c), rd_p4.c's decoder did not know that instruction and the store crashed (c0000005: TC 8c058dca,
 * hidden vector 67; batch 22). */
void FileDlg_ReleasePreview(u8 *window)
{
    s32 item_value;
    u8 *preview;

    item_value = Lib_WindowItemGetValue(window, 0x70000008);
    if (item_value != 0) {
        *(u32 *)((u8 *)(uintptr_t)(u32)item_value + 0x5a8) = 0;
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
