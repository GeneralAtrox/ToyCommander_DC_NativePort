#include "game.h"

/* Dot product of the accumulated vector (fr12..fr14) with the difference a - b.
 * fr15 is cleared first, as the fourth lane of both 4-vectors fed to sh4_fipr. */
f32 VecAcc_DotDiff(const Vec3 *a, const Vec3 *b)
{
    f32 acc[4];
    f32 diff[4];

    sh4_set_fr(15, 0.0f);

    acc[0] = sh4_fr(VACC_Z);
    acc[1] = sh4_fr(VACC_Y);
    acc[2] = sh4_fr(VACC_X);
    acc[3] = 0.0f;

    diff[0] = a->z - b->z;
    diff[1] = a->y - b->y;
    diff[2] = a->x - b->x;
    diff[3] = 0.0f;

    return sh4_fipr(acc, diff);
}
