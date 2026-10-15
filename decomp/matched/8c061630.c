#include "tc_rt.h"

void fn_8c061630(u32 param_r4, u32 param_r0)
{
    TcArgs args = { { param_r4, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 i;

    wrf32(0x8cffdffc, sh4_fr(13));
    wrf32(0x8cffdff8, sh4_fr(14));
    wrf32(0x8cffdff4, sh4_fr(15));

    sh4_frchg();
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(0x8cffdff4 + 4 * i);
    }
    (void)tc_call(param_r0, &args);
    sh4_frchg();

    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);
    sh4_frchg();

    sh4_set_fr(15, rdf32(0x8cffdff4));
    sh4_set_fr(14, rdf32(0x8cffdff8));
    sh4_set_fr(13, rdf32(0x8cffdffc));
    sh4_set_fr(12, rdf32(0x8cffe000));
}
