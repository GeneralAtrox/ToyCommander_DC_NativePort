#include "game.h"

/* Scales v to unit length and writes it to out. Uses the SH-4 reciprocal square root (fsrra), so the result is
 * not exactly 1/length. */
void Vec3_Normalize(Vec3 *out, const Vec3 *v)
{
    f32 padded[4];
    f32 lengthSq;
    f32 invLength;

    padded[0] = v->x;
    padded[1] = v->y;
    padded[2] = v->z;
    padded[3] = 0.0f;

    lengthSq = sh4_fipr(padded, padded);
    invLength = sh4_fsrra(lengthSq);

    out->x = padded[0] * invLength;
    out->y = padded[1] * invLength;
    out->z = padded[2] * invLength;
}
