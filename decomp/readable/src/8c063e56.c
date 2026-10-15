#include "game.h"

/* Squad interpolation: slerp q0 -> q3 and q1 -> q2 at t, then slerp between those two results with the
 * blend weight 2 * t * (1 - t). The arguments out, q1 and q2 are also kept in a small spill area. */
Quat *Quat_Squad(Quat *out, const Quat *q0, const Quat *q1, const Quat *q2, const Quat *q3, f32 t)
{
    u32 saved_args[3];
    Quat outer_pair = {0};
    Quat inner_pair = {0};
    f32 blend;

    saved_args[0] = (u32)(uintptr_t)out;
    saved_args[1] = (u32)(uintptr_t)q1;
    saved_args[2] = (u32)(uintptr_t)q2;

    Quat_SlerpDirect(&outer_pair, q0, q3, t);
    Quat_SlerpDirect(&inner_pair, q1, q2, t);

    blend = (1.0f - t) * t;
    blend = blend * 2.0f;

    Quat_SlerpDirect(out, &outer_pair, &inner_pair, blend);

    return out;
}
