#include "game.h"

/* Writes the inverse of a rigid transform: the transposed rotation, and the position -(rot^T * pos). */
Transform *Transform_Invert(Transform *out, const Transform *xf)
{
    Mat3_Transpose(&out->rot, &xf->rot);
    Mat3_MulVec3(&out->pos, &out->rot, &xf->pos);
    out->pos.x = -out->pos.x;
    out->pos.y = -out->pos.y;
    out->pos.z = -out->pos.z;
    return out;
}
