#include "game.h"

/* Subtracts v from the vector accumulator and returns the squared length of v.
 * The accumulator is kept in fr12..fr14 (see VACC_X/Y/Z), so it is updated in place. */
f32 VecAcc_SubGetLengthSq(const Vec3 *v)
{
    f32 components[4];

    sh4_set_fr(VACC_X, sh4_fr(VACC_X) - v->x);
    sh4_set_fr(VACC_Y, sh4_fr(VACC_Y) - v->y);
    sh4_set_fr(VACC_Z, sh4_fr(VACC_Z) - v->z);

    components[0] = v->z;
    components[1] = v->y;
    components[2] = v->x;
    components[3] = 0.0f;

    return sh4_fipr(components, components);
}
