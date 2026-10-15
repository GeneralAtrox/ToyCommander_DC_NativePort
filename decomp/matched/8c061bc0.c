#include "tc_rt.h"

void fn_8c061bc0(void)
{
    f32 v[4];

    /* fldi0 fr15: fr15 = 0.0f, before the ftrv in the delay slot */
    sh4_set_fr(15, 0.0f);

    /* _ftrv xmtrx,fv12: fv12 = XMTRX * (fr12, fr13, fr14, fr15) */
    v[0] = sh4_fr(12);
    v[1] = sh4_fr(13);
    v[2] = sh4_fr(14);
    v[3] = 0.0f;
    sh4_ftrv(v);
    sh4_set_fr(12, v[0]);
    sh4_set_fr(13, v[1]);
    sh4_set_fr(14, v[2]);
    sh4_set_fr(15, v[3]);
}
