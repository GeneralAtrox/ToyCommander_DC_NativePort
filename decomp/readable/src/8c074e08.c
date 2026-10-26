#include "game.h"

/* Writes the point t of the way from the vector at param_r5 to the vector at param_r6
 * into the vector stored at param_r4 + 0x14. */
void fn_8c074e08(s32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    const f32 *from = (const f32 *)(uintptr_t)param_r5;
    const f32 *to = (const f32 *)(uintptr_t)param_r6;
    f32 *out = (f32 *)((u8 *)(uintptr_t)(u32)param_r4 + 0x14);
    f32 t = param_fr4;
    f32 x = from[0];
    f32 y = from[1];
    f32 z = from[2];
    f32 dx = to[0] - x;
    f32 dy = to[1] - y;
    f32 dz = to[2] - z;

    out[2] = sh4_fmac(t, dz, z);
    out[1] = sh4_fmac(t, dy, y);
    out[0] = sh4_fmac(t, dx, x);
}
