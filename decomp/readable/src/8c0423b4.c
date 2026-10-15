#include "game.h"

/* Tests whether p lies in the view cone of xf: the angle between xf's z axis and the direction from xf->pos
 * to p must be less than half of angle. Returns 1 when inside, and also when p is (nearly) at xf->pos. */
s32 Transform_InViewCone(const Transform *xf, const Vec3 *p, s32 angle)
{
    Vec3 axis;
    f32 dist_sq;
    f32 dot;
    f32 inv_len;
    f32 cos_to_p;
    f32 cos_half;

    VecAcc_Load(p);
    VecAcc_Sub(&xf->pos);
    dist_sq = VecAcc_LengthSq();
    if (!(dist_sq > 0.0001f)) {
        return 1;
    }

    axis.x = xf->rot.row[0].z;
    axis.y = xf->rot.row[1].z;
    axis.z = xf->rot.row[2].z;
    dot = VecAcc_DotXyz(axis.x, axis.y, axis.z);

    inv_len = sh4_fsrra(dist_sq);
    cos_to_p = dot * inv_len;

    cos_half = Math_Cos(angle >> 1);
    return (cos_to_p > cos_half) ? 1 : 0;
}
