#include "game.h"

/* Sets m to its forward basis, then multiplies m by a copy of that basis with the first row negated. */
void Mat3_FromForwardReflect(Mat3 *m, const Vec3 *forward)
{
    Mat3 flipped;

    Mat3_FromForward(m, forward, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    flipped = *m;
    flipped.row[0].x = -flipped.row[0].x;
    flipped.row[0].y = -flipped.row[0].y;
    flipped.row[0].z = -flipped.row[0].z;

    Mat3_Transpose(m, m);
    Mat3_Mul(m, m, &flipped);
}
