#include "game.h"

/* Normalizes the vector whose squared length is returned by VecAcc_LengthSq:
 * scales fr12..fr14 by the reciprocal square root of that length. */
void VecAcc_Normalize(void)
{
    f32 lengthSq = VecAcc_LengthSq();
    f32 invLength = sh4_fsrra(lengthSq);

    sh4_set_fr(13, sh4_fr(13) * invLength);
    sh4_set_fr(14, sh4_fr(14) * invLength);
    sh4_set_fr(12, sh4_fr(12) * invLength);
}
