#include "game.h"

/* out = inverse of m, computed as adjugate(m) / determinant(m). */
void Mat3_Invert(Mat3 *out, const Mat3 *m, f32 unused_fr4, f32 pass_fr5)
{
    f32 det = Mat3_Determinant(m);
    f32 inv_det = 1.0f / det;

    (void)unused_fr4;
    (void)pass_fr5;

    Mat3_Adjugate(out, m);
    Mat3_Scale(out, out, inv_det);
}
