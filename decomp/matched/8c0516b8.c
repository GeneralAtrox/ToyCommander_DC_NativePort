#include "tc_rt.h"

/* s[k] = the word at @(4k,r15) at the call. */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        args->s[k] = rd32(sp + 4 * k);
    }
}

/* fr4..fr11 at the call. */
static void set_fr_args(TcArgs *args, f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8, f32 fr9, f32 fr10, f32 fr11)
{
    args->fr[0] = fr4;
    args->fr[1] = fr5;
    args->fr[2] = fr6;
    args->fr[3] = fr7;
    args->fr[4] = fr8;
    args->fr[5] = fr9;
    args->fr[6] = fr10;
    args->fr[7] = fr11;
}

/* jsr 8c068140 with fr4 as its argument; returns fr0. */
static f32 call_c068140(u32 sp, f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8, f32 fr9, f32 fr10, f32 fr11)
{
    TcArgs args = {{0}, {0}, {0}};

    set_fr_args(&args, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_stack_args(&args, sp);
    return tc_callf(0x8c068140u, &args);
}

void fn_8c0516b8(s32 param_r4, u32 param_s0, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8, f32 param_fr9, f32 param_fr10, f32 param_fr11)
{
    /* r15 after the prologue: entry r15 is 0x8cffe000, the frame is 0x80 bytes below it */
    u32 sp = 0x8cffdf80u;
    u32 r4 = (u32)param_r4;
    u32 r5;
    u32 r6;
    u32 glob;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;
    f32 fr6 = param_fr6;
    f32 fr7 = param_fr7;
    f32 fr8 = param_fr8;
    f32 fr9 = param_fr9;
    f32 fr10 = param_fr10;
    f32 fr11 = param_fr11;
    TcArgs args = {{0}, {0}, {0}};

    (void)param_s0;

    wrf32(sp + 0x44, param_fr4);
    wrf32(sp + 0x48, param_fr5);
    wrf32(sp + 0x4c, param_fr6);
    wrf32(sp + 0x50, param_fr7);
    wrf32(sp + 0x20, param_fr8);
    wrf32(sp + 0x24, param_fr9);
    wrf32(sp + 0x2c, param_fr10);
    wrf32(sp + 0x30, param_fr11);
    fr3 = rdf32(sp + 0x80);
    wrf32(sp, fr3);
    if (r4 == 0) {
        return;
    }

    r5 = r4;
    r6 = (r5 != 0) ? rd32(r5 + 0x34) : 0u;
    glob = (r6 != 0) ? 0x8c0fc57cu : 0x8c0fc4fcu;
    wr32(glob + 0xc, r4);
    args.r[0] = glob;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = 0;
    set_fr_args(&args, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_stack_args(&args, sp);
    (void)tc_call(0x8c0553fcu, &args);

    /* fr0 results of the four 8c068140 calls go to the frame */
    fr3 = rdf32(0x8c05192cu);
    fr4 = rdf32(sp + 0x44) + fr3;
    wrf32(sp + 0x34, call_c068140(sp, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    fr3 = rdf32(0x8c05192cu);
    fr4 = rdf32(sp + 0x48) + fr3;
    wrf32(sp + 0x3c, call_c068140(sp, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    fr3 = rdf32(0x8c05192cu);
    fr4 = rdf32(sp + 0x4c) + fr3;
    wrf32(sp + 0x38, call_c068140(sp, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    fr3 = rdf32(0x8c05192cu);
    fr4 = rdf32(sp + 0x50) + fr3;
    wrf32(sp + 0x40, call_c068140(sp, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* first 8c0583a6 call: stack word 0xe0000000 pushed */
    fr4 = rdf32(sp + 0x24);
    fr5 = rdf32(sp + 0x20);
    fr3 = rdf32(sp + 0x3c);
    wrf32(sp + 0x1c, fr3);
    fr3 = rdf32(sp + 0x34);
    wrf32(sp + 0x28, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x5c, fr3);
    fr2 = rdf32(sp + 0x28);
    wrf32(sp + 0x60, fr2);
    fr3 = rdf32(sp + 0x1c);
    wrf32(sp + 0x64, fr3);
    fr3 = rdf32(sp);
    wrf32(sp + 0x68, fr3);
    wrf32(sp + 0x54, fr5);
    wrf32(sp + 0x58, fr4);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    args.r[0] = sp + 0x60;
    args.r[1] = sp + 0x58;
    args.r[2] = 0xffffffffu;
    args.r[3] = 0xff000000u;
    set_fr_args(&args, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_stack_args(&args, sp);
    (void)tc_call(0x8c0583a6u, &args);

    /* second 8c0583a6 call */
    fr5 = rdf32(sp + 0x28);
    fr4 = rdf32(sp + 0x30);
    fr3 = rdf32(sp + 0x40);
    wrf32(sp + 0x14, fr3);
    fr3 = rdf32(sp + 0x3c);
    wrf32(sp + 0x10, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x60, fr3);
    fr2 = rdf32(sp + 0x10);
    wrf32(sp + 0x64, fr2);
    fr3 = rdf32(sp + 0x14);
    wrf32(sp + 0x68, fr3);
    fr3 = rdf32(sp + 0x4);
    wrf32(sp + 0x6c, fr3);
    wrf32(sp + 0x58, fr4);
    wrf32(sp + 0x5c, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    args.r[0] = sp + 0x64;
    args.r[1] = sp + 0x5c;
    args.r[2] = 0xffffffffu;
    args.r[3] = 0xff000000u;
    set_fr_args(&args, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_stack_args(&args, sp);
    (void)tc_call(0x8c0583a6u, &args);

    /* third 8c0583a6 call */
    fr4 = rdf32(sp + 0x38);
    fr5 = rdf32(sp + 0x28);
    fr3 = rdf32(sp + 0x48);
    wrf32(sp + 0xc, fr3);
    fr3 = rdf32(sp + 0x3c);
    wrf32(sp + 0x10, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x64, fr3);
    fr2 = rdf32(sp + 0x10);
    wrf32(sp + 0x68, fr2);
    fr3 = rdf32(sp + 0xc);
    wrf32(sp + 0x6c, fr3);
    fr3 = rdf32(sp + 0x8);
    wrf32(sp + 0x70, fr3);
    wrf32(sp + 0x5c, fr5);
    wrf32(sp + 0x60, fr4);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    args.r[0] = sp + 0x68;
    args.r[1] = sp + 0x60;
    args.r[2] = 0xffffffffu;
    args.r[3] = 0xff000000u;
    set_fr_args(&args, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_stack_args(&args, sp);
    (void)tc_call(0x8c0583a6u, &args);

    /* fourth 8c0583a6 call: stack word 0xf0000000 pushed */
    fr5 = rdf32(sp + 0x3c);
    fr4 = rdf32(sp + 0x38);
    fr3 = rdf32(sp + 0x4c);
    wrf32(sp + 0x24, fr3);
    fr3 = rdf32(sp + 0x44);
    wrf32(sp + 0x20, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x68, fr3);
    fr2 = rdf32(sp + 0x20);
    wrf32(sp + 0x6c, fr2);
    fr3 = rdf32(sp + 0x24);
    wrf32(sp + 0x70, fr3);
    fr3 = rdf32(sp + 0xc);
    wrf32(sp + 0x74, fr3);
    wrf32(sp + 0x60, fr4);
    wrf32(sp + 0x64, fr5);
    sp -= 4;
    wr32(sp, 0xf0000000u);
    args.r[0] = sp + 0x6c;
    args.r[1] = sp + 0x64;
    args.r[2] = 0xffffffffu;
    args.r[3] = 0xff000000u;
    set_fr_args(&args, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_stack_args(&args, sp);
    (void)tc_call(0x8c0583a6u, &args);
}
