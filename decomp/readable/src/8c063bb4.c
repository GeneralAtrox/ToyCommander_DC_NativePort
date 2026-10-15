#include "game.h"

/* Computes sin(angle) from param_fr7 (half-turn scaling), stores the
 * scaled input vector and cos(angle) into the output block at param_r4. */
Quat *Quat_FromAxisAngleF(Quat *out, f32 x, f32 y, f32 z, f32 angle)
{
    u32 param_r4 = (u32)(uintptr_t)out;
    f32 *out_local = (f32 *)(uintptr_t)param_r4;
    f32 angle_local = angle * 0.5f;
    f32 scale;

    scale = sinf(angle_local);
    out_local[3] = cosf(angle_local);

    out_local[2] = z * scale;
    out_local[1] = y * scale;
    out_local[0] = x * scale;

    return (Quat *)(uintptr_t)param_r4;
}
