#include "game.h"

/* Draws the 16-point ring of an axis: the ring lies around axis, in the frame's space, turned into view space. */
void Draw_MakeAxisRing16(const Mat3 *frame, Vec3 *out, const Vec3 *axis)
{
    Vec3 forward;
    Mat3 forward_basis;
    Mat3 local_basis;

    Mat3_MulVec3Transposed(&forward, frame, axis, 0.0f, 0.0f, 0.0f, sh4_fr(7));
    Mat3_FromForward(&forward_basis, &forward, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sh4_fr(9), 0.0f, sh4_fr(11));
    Mat3_Transpose(&local_basis, &forward_basis);
    Mat3_Mul(&forward_basis, frame, &local_basis);
    Mat3_Mul(&local_basis, &g_viewTransform.rot, &forward_basis);
    Mat3_RingPoints16(&local_basis, out);
}
