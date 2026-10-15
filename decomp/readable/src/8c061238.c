#include "game.h"

/* Replaces the VecAcc_* accumulator with the cross product (v x acc) and returns the
 * product accX * v->z that the cross product reuses. */
f32 VecAcc_RevCross(const Vec3 *v)
{
    f32 accX = sh4_fr(VACC_X);
    f32 accY = sh4_fr(VACC_Y);
    f32 accZ = sh4_fr(VACC_Z);
    f32 accXVz = accX * v->z;
    f32 accZVy = accZ * v->y;
    f32 accZVx = accZ * v->x;
    f32 accYVx = accY * v->x;
    f32 accYVz = accY * v->z;
    f32 vyAccX = v->y * accX;

    sh4_set_fr(VACC_Z, accYVx - vyAccX);
    sh4_set_fr(VACC_Y, accXVz - accZVx);
    sh4_set_fr(VACC_X, accZVy - accYVz);

    return accXVz;
}
