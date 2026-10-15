#include "game.h"

/* Stores the translation held in the vector accumulator (fr12..fr14) into out as x, y, z. */
void Xmtrx_StoreTranslation(Vec3 *out)
{
    out->z = sh4_xf(VACC_Z);
    out->y = sh4_xf(VACC_Y);
    out->x = sh4_xf(VACC_X);
}
