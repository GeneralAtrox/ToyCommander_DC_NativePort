#include "tc_rt.h"

/* Like 8c061630, but PR is set to 8c06163e: the routine param_r0 returns past 8c061630's own frchg. */
void fn_8c061698(u32 param_r4, u32 param_r0)
{
    TcArgs args = { { 0 } };
    f32 s13 = sh4_fr(13);
    f32 s14 = sh4_fr(14);
    f32 s15 = sh4_fr(15);

    sh4_frchg();
    args.r[0] = param_r4;
    tc_call(param_r0, &args);
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);
    sh4_frchg();
    sh4_set_fr(15, s15);
    sh4_set_fr(14, s14);
    sh4_set_fr(13, s13);
    sh4_set_fr(12, rdf32(0x8cffe000u));
}
