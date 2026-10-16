#include "game.h"

/* Writes a 4-float record at the output cursor (r14), calls fn_8c074e08 with the
   parametric step along the segment (1.0 when the x extent is degenerate), then
   stores the 0xe0000000 tag over the first word, the alpha in the last word, and
   advances the cursor by 32 bytes. */
void fn_8c0716b4(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    const f32 *from = (const f32 *)(uintptr_t)param_1;
    const f32 *to = (const f32 *)(uintptr_t)param_2;
    u32 cursor = sh4_r(14);
    f32 *record = (f32 *)(uintptr_t)cursor;
    f32 nearZ = g_nearZ;
    f32 invNearZ = g_invNearZ;
    f32 dx = from[0] - to[0];
    f32 absDx = dx;
    f32 step = 1.0f;
    f32 zOffset;

    if (absDx < 0.0f) {
        absDx = -absDx;
    }
    if (absDx > 1e-6f) {
        step = (from[0] - nearZ) / dx;
    }

    record[0] = nearZ;
    record[3] = invNearZ;
    zOffset = to[2] * to[0] - from[2];
    record[1] = (from[1] + step * (to[1] * to[0] - from[1])) * invNearZ;
    record[2] = (from[2] + step * zOffset) * invNearZ;

    fn_8c074e08((s32)cursor, param_r5, param_3, step);

    *(u32 *)record = 0xe0000000u;
    record[4] = g_vtxAlpha;
    sh4_set_r(14, cursor + 32u);
}
