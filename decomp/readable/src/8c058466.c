#include "game.h"

/* Sets the clip rectangle (x0, y0)-(x1, y1), in pixels. Each vertex list in use gets a clip command in 32-pixel
 * tiles; the Kamui clip rect gets the same rectangle with its y edges scaled by the frame buffer's y scale. */
void Pvr_SetClipRect(s32 x0, s32 y0, s32 x1, s32 y1)
{
    PvrListPtrs *lists = &g_listPtrs;
    s32 tile_x0 = x0 >> PVR_TILE_SHIFT;
    s32 tile_y0 = y0 >> PVR_TILE_SHIFT;
    s32 tile_x1 = x1 >> PVR_TILE_SHIFT;
    s32 tile_y1 = y1 >> PVR_TILE_SHIFT;
    f32 y_scale;
    s32 scaled_y0;
    s32 scaled_y1;
    f32 scaled_y0_f;
    f32 scaled_y1_f;
    s32 km_y0;
    s32 km_y1;

    if (lists->trans_mod != 0) {
        Lib_VtxListSelectTransMod();
        Pvr_EmitListClip(PVR_CLIP_PCW_TRANS_MOD, tile_x0, tile_y0, tile_x1, tile_y1);
    }
    if (lists->opaque_mod != 0) {
        Lib_VtxListSelectOpaqueMod();
        Pvr_EmitListClip(PVR_CLIP_PCW_OPAQUE_MOD, tile_x0, tile_y0, tile_x1, tile_y1);
    }
    if (lists->punch_through != 0) {
        Lib_VtxListSelectPunchThrough();
        Pvr_EmitListClip(PVR_CLIP_PCW_PUNCH, tile_x0, tile_y0, tile_x1, tile_y1);
    }
    if (lists->translucent != 0) {
        Lib_VtxListSelectTranslucent();
        Pvr_EmitListClip(PVR_CLIP_PCW_TRANSLUCENT, tile_x0, tile_y0, tile_x1, tile_y1);
    }
    if (lists->opaque != 0) {
        Lib_VtxListSelectOpaque();
        Pvr_EmitListClip(PVR_CLIP_PCW_OPAQUE, tile_x0, tile_y0, tile_x1, tile_y1);
    }

    y_scale = g_frameBufferYScale;
    scaled_y0 = sh4_ftrc((f32)y0 * y_scale);
    scaled_y0_f = (f32)scaled_y0;
    scaled_y1 = sh4_ftrc((f32)y1 * y_scale);
    scaled_y1_f = (f32)scaled_y1;
    km_y0 = sh4_ftrc(scaled_y0_f);
    km_y1 = sh4_ftrc(scaled_y1_f);

    Km_SetClipRect((u32)x0, (u32)km_y0, (u32)x1, (u32)km_y1);
}
