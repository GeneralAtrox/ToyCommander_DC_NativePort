#include "game.h"

/* Scales the vector in fr12..fr14 to unit length. A vector whose squared length is
 * at or below 1e-12f is set to zero instead. */
void VecAcc_NormalizeOrZero(void)
{
    f32 lengthSq;
    f32 invLength;
    f32 x;
    f32 y;
    f32 z;

    lengthSq = VecAcc_LengthSq();
    if (lengthSq > 1e-12f) {
        invLength = sh4_fsrra(lengthSq);
        x = sh4_fr(12);
        y = sh4_fr(13);
        z = sh4_fr(14);
        x = x * invLength;
        y = y * invLength;
        z = z * invLength;
        sh4_set_fr(12, x);
        sh4_set_fr(13, y);
        sh4_set_fr(14, z);
    } else {
        sh4_set_fr(12, 0.0f);
        sh4_set_fr(13, 0.0f);
        sh4_set_fr(14, 0.0f);
    }
}
