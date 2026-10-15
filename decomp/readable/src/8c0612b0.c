#include "game.h"

/* Squared distance from the scaled vector v to the accumulator (fr14 = x, fr13 = y, fr12 = z). */
f32 VecAcc_DistSqToScaled(const Vec3 *v, f32 scale)
{
    f32 diff[4];

    diff[0] = v->z * scale - sh4_fr(VACC_Z);
    diff[1] = v->y * scale - sh4_fr(VACC_Y);
    diff[2] = v->x * scale - sh4_fr(VACC_X);
    diff[3] = 0.0f;
    return sh4_fipr(diff, diff);
}
