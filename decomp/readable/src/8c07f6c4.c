#include "game.h"

/* Component-wise difference of two 3-float vectors: dst = a - b.
   All inputs are read before any output is written, so dst may alias a or b.
   Returns dst. */
f32 *Lib_Vec3SubB(f32 *out, const f32 *a, const f32 *b)
{
    u32 param_1 = (u32)(uintptr_t)out;
    u32 param_2 = (u32)(uintptr_t)a;
    u32 param_3 = (u32)(uintptr_t)b;
    f32 *dst = out;
    f32 *a_local = (f32 *)(uintptr_t)param_2;
    f32 *b_local = (f32 *)(uintptr_t)param_3;
    f32 diff_x;
    f32 diff_y;
    f32 diff_z;

    diff_x = a_local[0] - b_local[0];
    diff_y = a_local[1] - b_local[1];
    diff_z = a_local[2] - b_local[2];

    dst[2] = diff_z;
    dst[1] = diff_y;
    dst[0] = diff_x;
    return (f32 *)(uintptr_t)param_1;
}
