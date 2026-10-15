#include "tc_rt.h"

void fn_8c061bb4(void)
{
    f32 v[4];

    v[0] = sh4_fr(12);
    v[1] = sh4_fr(13);
    v[2] = sh4_fr(14);
    v[3] = 1.0f;
    sh4_ftrv(v);
    sh4_set_fr(12, v[0]);
    sh4_set_fr(13, v[1]);
    sh4_set_fr(14, v[2]);
    sh4_set_fr(15, v[3]);
}
