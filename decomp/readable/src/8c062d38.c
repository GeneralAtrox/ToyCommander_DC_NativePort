#include "game.h"

/* Multiplies v by the 3x3 matrix m into out: loads m into XMTRX, then transforms the direction v. */
Vec3 *Mat3_MulVec3(Vec3 *out, const Mat3 *m, const Vec3 *v)
{
    Xmtrx_LoadMat3(m);
    Xmtrx_TransformDir(out, v);
    return out;
}
