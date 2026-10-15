#include "tc_rt.h"

void fn_8c061a7c(u32 param_1)
{
    TcArgs args = { { param_1, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    f32 sin_v;
    f32 cos_v;
    int i;

    sh4_frchg();
    sh4_set_fr(2, 0.0f);
    sh4_fsca(param_1, &sin_v, &cos_v);
    sh4_set_fr(4, sin_v);
    sh4_set_fr(5, cos_v);
    sh4_set_fr(1, 0.0f);
    sh4_set_fr(8, 0.0f);
    sh4_set_fr(0, 1.0f);
    sh4_set_fr(10, cos_v);
    sh4_set_fr(6, sin_v);
    sh4_set_fr(9, sin_v);
    sh4_set_fr(6, -sh4_fr(6));
    sh4_set_fr(4, 0.0f);

    for (i = 0; i < 8; i++) {
        args.fr[i] = sh4_fr(i + 4);
    }
    (void)tc_call(0x8c0613b8, &args);
    return;
}
