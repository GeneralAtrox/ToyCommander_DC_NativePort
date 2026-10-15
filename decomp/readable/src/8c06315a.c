#include "game.h"

/* Rotates an inertia matrix: out = rot * (m * rot^T), computed through a temporary. */
void Mat3_RotateInertia(Mat3 *out, const Mat3 *rot, const Mat3 *m)
{
    Mat3 tmp;

    Mat3_MulTransposed(&tmp, m, rot);
    Mat3_Mul(out, rot, &tmp);
}
