#include "game.h"

/* Replaces the accumulator with v - accumulator, component by component. */
void VecAcc_RevSub(const Vec3 *v)
{
    f32 old_x = sh4_fr(VACC_X);
    f32 old_y = sh4_fr(VACC_Y);
    f32 old_z = sh4_fr(VACC_Z);

    sh4_set_fr(VACC_X, v->x - old_x);
    sh4_set_fr(VACC_Y, v->y - old_y);
    sh4_set_fr(VACC_Z, v->z - old_z);
}
