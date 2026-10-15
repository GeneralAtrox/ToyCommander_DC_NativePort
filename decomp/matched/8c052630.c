#include "tc_rt.h"

static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c052630(u32 param_r4, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    /* r15 after 7 register saves (0x1c) and add #-0x4c (0x4c) */
    u32 sp = 0x8cffe000u - 0x68u;
    u32 r4;
    u32 r12;
    u32 q;
    u32 vq;
    f32 f0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    wr32(sp + 0x30, param_r4);
    wrf32(sp + 0x20, param_fr4);
    wrf32(sp + 0x24, param_fr5);

    r12 = rd32(0x8c0fc384u);
    args.r[0] = r12;
    args.r[1] = param_r4;
    q = tc_call(0x8c0525bau, &args);
    if (q == 0 || rd32(q) == 0) {
        return;
    }

    fr3 = rdf32(q + 0x14);
    fr2 = param_fr4 - fr3;
    wrf32(sp + 0x2c, fr2);
    fr3 = rdf32(q + 0x18);
    fr2 = param_fr5 - fr3;
    wrf32(sp + 0x28, fr2);

    fr3 = rdf32(0x8c052834u);
    fr4 = rdf32(sp + 0x2c);
    args.fr[0] = fr4 + fr3;
    f0 = tc_callf(0x8c068140u, &args);
    wrf32(sp, f0);

    fr3 = rdf32(0x8c052834u);
    fr4 = rdf32(sp + 0x28);
    args.fr[0] = fr4 + fr3;
    f0 = tc_callf(0x8c068140u, &args);
    wrf32(sp + 4, f0);

    fr2 = rdf32(sp);
    fr3 = rdf32(q + 0x1c);
    fr2 = fr2 + fr3;
    wrf32(sp + 0xc, fr2);
    fr3 = rdf32(q + 0x20);
    fr2 = rdf32(sp + 4);
    fr2 = fr2 + fr3;
    wrf32(sp + 8, fr2);

    if (rd32(q) != rd32(0x8c0a76f4u) || rd32(0x8c0fc388u) == 0) {
        wr8(0x8c0fc5c5u, (u8)((rd8(0x8c0fc5c5u) & 0x9f) | 0x20));
        vq = rd32(q);
        if (vq != 0) {
            args.r[0] = 0x8c0fc5bcu;
            wr32(0x8c0fc5bcu + 0xcu, vq);
            tc_call(0x8c0553fcu, &args);
        }
        wr8(0x8c0fc5c5u, (u8)(rd8(0x8c0fc5c5u) & 0x9f));
        wr32(0x8c0a76f4u, rd32(q));
    }

    fr4 = rdf32(q + 0x8u);
    fr5 = rdf32(q + 0x4u);
    fr3 = rdf32(0x8c0a77a4u);
    args.r[2] = rd32(r12 + 0xcu);
    wrf32(sp + 0x10, fr3);
    r4 = sp + 0x3cu;
    wrf32(r4, 0.0f);
    fr2 = rdf32(sp);
    wrf32(r4 + 4, fr2);
    fr3 = rdf32(sp + 4);
    wrf32(r4 + 8, fr3);
    fr3 = rdf32(sp + 0x10);
    wrf32(r4 + 0xc, fr3);
    wrf32(sp + 0x34, fr5);
    wrf32(sp + 0x38, fr4);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    args.r[0] = sp + 0x40u;
    args.r[1] = sp + 0x38u;
    args.r[3] = 0xff000000u;
    fill_stack_args(&args, sp);
    tc_call(0x8c0583a6u, &args);

    fr3 = rdf32(0x8c0a77a4u);
    fr5 = rdf32(q + 0x8u);
    fr4 = rdf32(q + 0xcu);
    args.r[2] = rd32(r12 + 0xcu);
    r4 = sp + 0x40u;
    wrf32(sp + 0x18, fr3);
    wrf32(r4, 0.0f);
    fr2 = rdf32(sp + 0x10);
    wrf32(r4 + 4, fr2);
    fr3 = rdf32(sp + 0x8);
    wrf32(r4 + 8, fr3);
    fr3 = rdf32(sp + 0x18);
    wrf32(r4 + 0xc, fr3);
    wrf32(sp + 0x38, fr4);
    wrf32(sp + 0x3c, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    args.r[0] = sp + 0x44u;
    args.r[1] = sp + 0x3cu;
    args.r[3] = 0xff000000u;
    fill_stack_args(&args, sp);
    tc_call(0x8c0583a6u, &args);

    fr3 = rdf32(0x8c0a77a4u);
    fr5 = rdf32(q + 0x10u);
    fr4 = rdf32(q + 0x4u);
    args.r[2] = rd32(r12 + 0xcu);
    r4 = sp + 0x44u;
    wrf32(sp + 0x20, fr3);
    wrf32(r4, 0.0f);
    fr2 = rdf32(sp + 0x8);
    wrf32(r4 + 4, fr2);
    fr3 = rdf32(sp + 0x10);
    wrf32(r4 + 8, fr3);
    fr3 = rdf32(sp + 0x20);
    wrf32(r4 + 0xc, fr3);
    wrf32(sp + 0x3c, fr4);
    wrf32(sp + 0x40, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    args.r[0] = sp + 0x48u;
    args.r[1] = sp + 0x40u;
    args.r[3] = 0xff000000u;
    fill_stack_args(&args, sp);
    tc_call(0x8c0583a6u, &args);

    fr3 = rdf32(0x8c0a77a4u);
    fr5 = rdf32(q + 0x10u);
    fr4 = rdf32(q + 0xcu);
    args.r[2] = rd32(r12 + 0xcu);
    r4 = sp + 0x48u;
    wrf32(sp + 0x28, fr3);
    wrf32(r4, 0.0f);
    fr2 = rdf32(sp + 0x18);
    wrf32(r4 + 4, fr2);
    fr3 = rdf32(sp + 0x14);
    wrf32(r4 + 8, fr3);
    fr3 = rdf32(sp + 0x28);
    wrf32(r4 + 0xc, fr3);
    wrf32(sp + 0x40, fr4);
    wrf32(sp + 0x44, fr5);
    sp -= 4;
    wr32(sp, 0xf0000000u);
    args.r[0] = sp + 0x4cu;
    args.r[1] = sp + 0x44u;
    args.r[3] = 0xff000000u;
    fill_stack_args(&args, sp);
    tc_call(0x8c0583a6u, &args);

    sp += 0x10;
}
