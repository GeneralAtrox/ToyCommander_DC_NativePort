#include "game.h"

/* Component-wise difference of two 3-float vectors: dst = a - b.
   All inputs are read before any output is written, so dst may alias a or b.
   Returns dst. */
u32 fn_8c07f6c4(u32 param_1, u32 param_2, u32 param_3)
{
    f32 *dst = (f32 *)(uintptr_t)param_1;
    f32 *a = (f32 *)(uintptr_t)param_2;
    f32 *b = (f32 *)(uintptr_t)param_3;
    f32 diff_x;
    f32 diff_y;
    f32 diff_z;

    diff_x = a[0] - b[0];
    diff_y = a[1] - b[1];
    diff_z = a[2] - b[2];

    dst[2] = diff_z;
    dst[1] = diff_y;
    dst[0] = diff_x;
    return param_1;
}
