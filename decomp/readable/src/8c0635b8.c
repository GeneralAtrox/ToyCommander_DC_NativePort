#include "game.h"

/* Stores the vector accumulator (fr14/fr13/fr12) into out. */
void VecAcc_Store(Vec3 *out)
{
    out->x = sh4_fr(VACC_X);
    out->y = sh4_fr(VACC_Y);
    out->z = sh4_fr(VACC_Z);
}
