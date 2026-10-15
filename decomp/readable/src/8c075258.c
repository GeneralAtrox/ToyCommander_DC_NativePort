#include "game.h"

/* Resets the GFX state block that starts just after g_meshColorFn, passes it to the two
 * setup callees, then stores argb in the clear-color slots and runs the last callee on
 * the file dialog preview area. */
void Lib_GfxResetWithBgColor(u32 argb)
{
    u8 *clsMode = (u8 *)&g_clsMode;
    u8 *previewPvr = (u8 *)g_fileDlgPreviewPvr;
    u8 *gfxState = (u8 *)&g_meshColorFn + 4;
    u32 *gfxWords = (u32 *)gfxState;
    f32 *gfxFloats = (f32 *)gfxState;

    *(u32 *)(clsMode + 4) = argb;

    gfxWords[0] = 0x03f3ffffu;
    gfxWords[1] = 0u;
    gfxWords[2] = 0u;
    gfxWords[3] = 0u;
    gfxWords[4] = 0u;
    gfxWords[5] = 7u;
    gfxWords[6] = 0u;
    gfxWords[7] = 0u;
    gfxWords[8] = 1u;
    gfxWords[9] = 0u;
    gfxWords[10] = 0u;
    gfxWords[11] = 8u;
    gfxWords[12] = 6u;
    gfxWords[13] = 0u;
    gfxWords[14] = 0u;
    gfxWords[15] = 2u;
    gfxWords[16] = 0u;
    gfxWords[17] = 0u;
    gfxWords[18] = 0u;
    gfxWords[19] = 0u;
    gfxWords[20] = 0u;
    gfxWords[21] = 0u;
    gfxWords[22] = 0u;
    gfxWords[23] = 4u;
    gfxWords[24] = 3u;
    gfxWords[25] = 0u;
    gfxWords[26] = 0u;
    gfxWords[27] = 0u;
    gfxFloats[28] = 1.0f;
    gfxFloats[29] = 1.0f;
    gfxFloats[30] = 1.0f;
    gfxFloats[31] = 1.0f;
    gfxFloats[32] = 1.0f;
    gfxFloats[33] = 0.0f;
    gfxFloats[34] = 0.0f;
    gfxFloats[35] = 0.0f;
    gfxWords[40] = 0u;
    gfxWords[45] = 0u;
    gfxWords[46] = 0u;
    gfxWords[47] = 0u;

    (void)fn_8c08cdec((u32)(uintptr_t)gfxState);

    (void)fn_8c0898d8((s32)(uintptr_t)gfxState);

    *(u32 *)(previewPvr + 0x22c) = argb;
    *(u32 *)(previewPvr + 0x24c) = argb;
    *(u32 *)(previewPvr + 0x26c) = argb;

    (void)fn_8c089a04((u32)(uintptr_t)(previewPvr + 0x274), 0);
}
