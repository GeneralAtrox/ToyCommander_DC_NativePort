#include "game.h"

/* Offsets a UV pair into the 4x4 atlas cell that is current for g_gameTime. The cell index is
 * g_gameTime divided by the cycle period; the period is g_meshGroupParam, or MESH_UV_ATLAS_PERIOD when that is 0. */
void Mesh_UvAtlasAnim(f32 *out_uv, const f32 *uv)
{
    u16 group_param;
    u32 period;
    u32 frame;
    u32 column;
    u32 row;
    f32 cell_size;

    group_param = (u16)g_meshGroupParam;
    period = MESH_UV_ATLAS_PERIOD;
    if (group_param != 0) {
        period = group_param;
    }

    frame = Shc_DivU32(period, g_gameTime) & 15u;
    column = frame & 3u;
    row = frame >> 2;

    cell_size = 0.25f;
    out_uv[0] = sh4_fmac(cell_size, uv[0], (f32)column * cell_size);
    out_uv[1] = sh4_fmac(cell_size, uv[1], (f32)row * cell_size);
}
