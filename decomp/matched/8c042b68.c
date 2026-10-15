#include "tc_rt.h"

static void init_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        args->r[i] = 0u;
    }
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c042b68(f32 param_r4, s32 param_r5, s32 param_r6, f32 param_fr4)
{
    u32 entry_sp = 0x8cffe000u;
    u32 sp = entry_sp - 0x48u;
    u32 r5 = (u32)param_r5;
    u32 r4;
    u32 r2;
    u32 r1;
    u32 r0;
    u32 r12;
    u32 r13;
    s32 ftrc_val;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    TcArgs args;

    wr32(entry_sp - 4u, 0u);
    wr32(entry_sp - 8u, 0u);
    wr32(entry_sp - 12u, 0u);

    fr3 = 0.0f;
    wrf32(sp + 4u, param_r4);
    wr32(sp + 8u, (u32)param_r6);
    wrf32(sp, param_fr4);
    r2 = rd32(r5 + 0x18u);
    r1 = rd32(r5 + 0x1cu);
    wr32(sp + 0x30u, r2);
    wr32(sp + 0x34u, r1);
    r2 = rd32(r5 + 0x20u);
    wr32(sp + 0x38u, r2);
    wrf32(sp + 0x34u, fr3);

    r5 = sp + 0x30u;
    init_args(&args, sp);
    args.r[0] = sp + 0x18u;
    args.r[1] = r5;
    tc_call(0x8c0612f4u, &args);

    r2 = rd32(sp + 8u);
    r1 = rd32(r2 + 0x18u);
    r0 = rd32(r2 + 0x1cu);
    wr32(sp + 0x24u, r1);
    wr32(sp + 0x28u, r0);
    r1 = rd32(r2 + 0x20u);
    wr32(sp + 0x2cu, r1);
    wrf32(sp + 0x28u, fr3);

    r5 = sp + 0x24u;
    init_args(&args, sp);
    args.r[0] = sp + 0xcu;
    args.r[1] = r5;
    tc_call(0x8c0612f4u, &args);

    fr4 = rdf32(sp + 0x18u);
    init_args(&args, sp);
    args.r[0] = sp + 0xcu;
    args.r[1] = r5;
    args.fr[0] = fr4;
    fr0 = tc_callf(0x8c067f90u, &args);

    fr3 = rdf32(0x8c042c28u);
    fr2 = rdf32(sp + 0x20u);
    fr0 = fr0 * fr3;
    fr3 = 0.0f;
    ftrc_val = sh4_ftrc(fr0);
    r4 = (u32)ftrc_val;
    r13 = r4;
    if (fr3 > fr2) {
        r13 = 0u - r13;
    }

    fr4 = rdf32(sp + 0xcu);
    init_args(&args, sp);
    args.r[0] = r4;
    args.r[1] = r5;
    args.fr[0] = fr4;
    r12 = tc_call(0x8c0422c4u, &args);

    fr2 = rdf32(sp + 0x14u);
    fr3 = 0.0f;
    if (fr3 > fr2) {
        r12 = 0u - r12;
    }
    r12 = r12 - r13;
    fr0 = rdf32(sp);
    fr3 = (f32)(s32)r12;
    fr2 = (f32)(s32)r13;
    fr2 = fr0 * fr3 + fr2;
    ftrc_val = sh4_ftrc(fr2);
    r5 = (u32)ftrc_val;

    init_args(&args, sp);
    args.r[0] = rd32(sp + 4u);
    args.r[1] = r5;
    tc_call(0x8c062ca0u, &args);
}
