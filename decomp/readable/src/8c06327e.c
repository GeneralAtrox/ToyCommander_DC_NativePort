#include "game.h"

/* Maps a world point into the local frame of xf: subtract the position, then apply the
 * transpose of the rotation (Mat3_MulVec3Transposed). */
void Transform_InvTransformPoint(Vec3 *out, const Transform *xf, const Vec3 *p)
{
    Vec3 delta;

    delta.x = p->x - xf->pos.x;
    delta.y = p->y - xf->pos.y;
    delta.z = p->z - xf->pos.z;

    Mat3_MulVec3Transposed(out, &xf->rot, &delta, xf->pos.z, delta.z, xf->pos.y, xf->pos.x);
}
