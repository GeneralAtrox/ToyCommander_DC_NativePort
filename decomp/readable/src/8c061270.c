#include "game.h"

/* Dot product of *v with the vector accumulator held in fr12..fr14. */
f32 VecAcc_Dot(const Vec3 *v)
{
    f32 acc[4];
    f32 vec[4];

    vec[2] = v->x;
    vec[3] = 0.0f;
    vec[1] = v->y;
    sh4_set_fr(15, 0.0f);
    vec[0] = v->z;

    acc[0] = sh4_fr(VACC_Z);
    acc[1] = sh4_fr(VACC_Y);
    acc[2] = sh4_fr(VACC_X);
    acc[3] = 0.0f;

    return sh4_fipr(acc, vec);
}
