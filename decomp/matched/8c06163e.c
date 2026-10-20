#include "tc_rt.h"

void fn_8c06163e(u32 param_r2)
{
    TcArgs args = {0};
    u32 r15;
    u32 i;

    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);
    sh4_frchg();

    r15 = 0x8cffe000u;
    sh4_set_fr(15, rdf32(r15));
    r15 += 4u;
    sh4_set_fr(14, rdf32(r15));
    r15 += 4u;
    sh4_set_fr(13, rdf32(r15));
    r15 += 4u;
    sh4_set_fr(12, rdf32(r15));
    r15 += 4u;

    /* jmp @r2: tail call with the stack pointer at r15 (after the three loads). */
    for (i = 0; i < 8u; i++) {
        args.s[i] = rd32(r15 + 4u * i);
    }
    (void)tc_call(param_r2, &args);
}
