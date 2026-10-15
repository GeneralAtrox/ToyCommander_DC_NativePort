#include "game.h"

/* Distance between two points: the square root of their squared distance. */
f32 CamVec_Distance(const Vec3 *a, const Vec3 *b)
{
    f32 dist_sq;

    dist_sq = Vec3_DistanceSq(a, b);
    return sh4_fsqrt_rm(dist_sq);
}
