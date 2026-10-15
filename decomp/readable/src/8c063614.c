#include "game.h"

/* Subtracts v * scale from the accumulator held in fr12..fr14. */
void VecAcc_SubScaled(const Vec3 *v, f32 scale)
{
    f32 scaledX;
    f32 scaledY;
    f32 scaledZ;
    f32 accX;
    f32 accY;
    f32 accZ;

    scaledX = v->x * scale;
    scaledY = v->y * scale;
    scaledZ = v->z * scale;

    accX = sh4_fr(VACC_X) - scaledX;
    accY = sh4_fr(VACC_Y) - scaledY;
    accZ = sh4_fr(VACC_Z) - scaledZ;

    sh4_set_fr(VACC_X, accX);
    sh4_set_fr(VACC_Y, accY);
    sh4_set_fr(VACC_Z, accZ);
}
