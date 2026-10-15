#include "tc_rt.h"

/* s[0..7] = the words at @(0,r15)..@(28,r15) at the call. */
static void load_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c057f20(void)
{
    /* r15 is 0x8cffe000 at entry; the prologue pushes 4 registers (16 bytes)
       and then does add #-0x14,r15 (20 bytes). The locals are at sp+0..sp+0x10. */
    u32 sp = 0x8cffe000u - 0x24u;
    TcArgs args = {0};
    u32 r0;
    u32 r12;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr10;
    f32 fr11;

    if (rd32(0x8c0fcef8u) == 0) {
        return 0;
    }

    do {
        args.r[0] = rd32(0x8c0fcf00u);
        load_stack_args(&args, sp);
        r0 = tc_call(0x8c06cbe4u, &args);
    } while (r0 != 0x67u && r0 != 0x69u);

    load_stack_args(&args, sp);
    r0 = tc_call(0x8c057514u, &args);
    if (r0 == 0) {
        return 0;
    }

    fr3 = rdf32(0x8c0a77a0u);
    wrf32(sp + 0xcu, fr3);
    fr3 = rdf32(0x8c05808cu);
    wrf32(0x8c0a77a0u, fr3);

    args.r[0] = rd32(0x8c0fcef8u);
    if (args.r[0] != 0) {
        fr3 = rdf32(args.r[0] + 0x2cu);
    } else {
        fr3 = 0.0f;
    }
    wrf32(sp + 0x8u, fr3);

    r12 = rd32(0x8c0fcef8u);
    if (r12 != 0) {
        fr3 = rdf32(r12 + 0x28u);
    } else {
        fr3 = 0.0f;
    }
    wrf32(sp + 0x10u, fr3);

    fr3 = rdf32(0x8c0fc434u);
    fr11 = fr3;
    wrf32(sp, fr3);
    fr2 = rdf32(sp + 0x8u);
    fr3 = rdf32(0x8c0fc430u);
    fr11 = fr11 / fr2;
    wrf32(sp + 0x4u, fr3);
    fr1 = rdf32(sp + 0x10u);
    fr10 = fr3;
    fr10 = fr10 / fr1;

    args.r[0] = r12;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = fr3;
    args.fr[3] = rdf32(sp);
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = fr10;
    args.fr[7] = fr11;
    load_stack_args(&args, sp);
    (void)tc_callf(0x8c0518c6u, &args);

    fr3 = rdf32(sp + 0xcu);
    wrf32(0x8c0a77a0u, fr3);
    return 1;
}
