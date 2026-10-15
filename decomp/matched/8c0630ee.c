#include "tc_rt.h"

/* Builds the argument block for a call. s[] holds the words at @(0,r15)..@(28,r15) at the call. */
static void set_call_args(TcArgs *args, u32 r4, u32 r5, u32 r6, u32 sp)
{
    u32 i;

    args->r[0] = r4;
    args->r[1] = r5;
    args->r[2] = r6;
    args->r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c0630ee(u32 param_1, u32 param_r5)
{
    TcArgs args;
    f32 fr3;
    u32 sp;

    /* r15 is 0x8cffe000 at entry; the prologue lowers it by 4 + 4 + 0x24. */
    sp = 0x8cffe000u - 0x2cu;

    set_call_args(&args, param_1, param_r5, 0u, sp);
    tc_call(0x8c062310u, &args);

    fr3 = rdf32(param_1 + 0x0u);
    fr3 = -fr3;
    wrf32(sp + 0x0u, fr3);
    fr3 = rdf32(param_1 + 0x4u);
    fr3 = -fr3;
    wrf32(sp + 0x4u, fr3);
    fr3 = rdf32(param_1 + 0x8u);
    fr3 = -fr3;
    wrf32(sp + 0x8u, fr3);
    fr3 = rdf32(param_1 + 0xcu);
    wrf32(sp + 0xcu, fr3);
    fr3 = rdf32(param_1 + 0x10u);
    wrf32(sp + 0x10u, fr3);
    fr3 = rdf32(param_1 + 0x14u);
    wrf32(sp + 0x14u, fr3);
    fr3 = rdf32(param_1 + 0x18u);
    wrf32(sp + 0x18u, fr3);
    fr3 = rdf32(param_1 + 0x1cu);
    wrf32(sp + 0x1cu, fr3);
    fr3 = rdf32(param_1 + 0x20u);
    wrf32(sp + 0x20u, fr3);

    set_call_args(&args, param_1, param_1, 0u, sp);
    tc_call(0x8c062e1eu, &args);

    set_call_args(&args, param_1, param_1, sp, sp);
    tc_call(0x8c06161cu, &args);
}
