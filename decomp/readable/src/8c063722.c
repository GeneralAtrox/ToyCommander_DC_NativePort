#include "game.h"

/* Scales the vector in fr12..fr14 to unit length using its squared length.
 * Vectors at or below the minimum squared length fall back to a fixed axis. */
void VecAcc_NormalizeOrZAxis(void)
{
    f32 lengthSq;
    f32 invLength;

    lengthSq = VecAcc_LengthSq();
    if (lengthSq > 1e-12f) {
        invLength = sh4_fsrra(lengthSq);
        sh4_set_fr(13, sh4_fr(13) * invLength);
        sh4_set_fr(14, sh4_fr(14) * invLength);
        sh4_set_fr(12, sh4_fr(12) * invLength);
    } else {
        sh4_set_fr(13, 0.0f);
        sh4_set_fr(12, 1.0f);
        sh4_set_fr(14, sh4_fr(13));
    }
}
