#include "tc_rt.h"

/* BROKEN CONTROL: a plain call; the PR continuation 8c06163e's four ftrv are left out. */
void fn_8c061698(u32 param_r4, u32 param_r0)
{
    TcArgs args = { { 0 } };
    f32 s13 = sh4_fr(13);
    f32 s14 = sh4_fr(14);
    f32 s15 = sh4_fr(15);

    sh4_frchg();
    args.r[0] = param_r4;
    tc_call(param_r0, &args);
    sh4_frchg();
    sh4_set_fr(15, s15);
    sh4_set_fr(14, s14);
    sh4_set_fr(13, s13);
    sh4_set_fr(12, rdf32(0x8cffe000u));
}
