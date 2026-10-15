#include "tc_rt.h"

/* Stack arguments of a call: s0..s7 are the words at @(0,r15)..@(28,r15) at the call. */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        args->s[k] = rd32(sp + 4 * k);
    }
}

/* jsr 8c0583a6. sp is r15 at the call, after the push of the stack argument. */
static void call_583a6(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    fill_stack_args(&args, sp);
    (void)tc_call(0x8c0583a6u, &args);
}

u32 fn_8c0152ac(u32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs args = {0};
    /* r15 after the prologue: entry 0x8cffe000 minus 0x50 (saved registers and locals). */
    u32 sp = 0x8cffdfb0u;
    u32 r4;
    u32 r5 = (u32)param_r5;
    u32 r7 = (u32)param_r5;
    u8 b;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;

    if (r5 == 0) {
        return 0;
    }

    /* 8c0152c0..8c0152e6 */
    fr3 = rdf32(r5 + 0x28);
    wrf32(sp + 0x20, fr3);
    fr3 = rdf32(r5 + 0x2c);
    fr2 = fr5;
    wrf32(sp + 0x1c, fr3);
    fr0 = fr4;
    wrf32(sp + 0x00, param_fr6);
    fr3 = rdf32(sp + 0x1c);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x04, fr2);
    fr1 = rdf32(sp + 0x20);
    fr0 = fr0 + fr1;
    wrf32(sp + 0x10, fr0);
    wrf32(sp + 0x0c, fr5);
    wrf32(sp + 0x08, fr4);

    /* 8c01530c..8c015318: r13 = r5 is never zero here, so the bt/s is not taken */
    wr8(param_r4, (u8)(rd8(param_r4) | 8));
    wr32(param_r4 + 0x0c, r5);
    r5 = rd32(r5 + 0x34);

    /* 8c01531c..8c01532e */
    if (r5 == 0) {
        b = (u8)(rd8(param_r4 + 0x0a) | 8);
    } else {
        b = (u8)(rd8(param_r4 + 0x0a) & 0xf7);
    }
    fr5 = 1.0f;
    fr5 = fr5 + fr5;
    wr8(param_r4 + 0x0a, b);

    /* 8c015338..8c015344: the delay slot (fldi1 fr4) runs whether or not the branch is taken */
    fr4 = 1.0f;
    if ((rd8(param_r4 + 0x0a) & 4) == 0) {
        wrf32(sp + 0x14, fr4);
    } else {
        wrf32(sp + 0x14, fr5);
    }

    /* 8c015346..8c015358 */
    if ((rd8(param_r4 + 0x0a) & 2) == 0) {
        wrf32(sp + 0x18, fr4);
    } else {
        wrf32(sp + 0x18, fr5);
    }

    /* 8c01535a: jsr 8c0553fc */
    args.r[0] = param_r4;
    args.r[1] = r5;
    args.r[2] = param_r6;
    args.r[3] = r7;
    fill_stack_args(&args, sp);
    (void)tc_call(0x8c0553fcu, &args);

    /* 8c015360..8c01538e: first 8c0583a6 call, r4 = sp+0x2c */
    fr3 = 0.0f;
    wrf32(sp + 0x2c, fr3);
    fr2 = rdf32(sp + 0x08);
    fr5 = 0.0f;
    wrf32(sp + 0x30, fr2);
    fr3 = rdf32(sp + 0x0c);
    wrf32(sp + 0x34, fr3);
    fr3 = rdf32(sp + 0x00);
    fr4 = 0.0f;
    wrf32(sp + 0x38, fr3);
    wrf32(sp + 0x24, fr5);
    wrf32(sp + 0x28, fr4);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    call_583a6(sp, sp + 0x30, sp + 0x28, param_r6, 0xff000000u);

    /* 8c0153a0..8c0153d2 */
    fr4 = rdf32(sp + 0x18);
    r4 = sp + 0x30;
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x14);
    fr5 = 0.0f;
    wrf32(r4 + 0x04, fr2);
    fr3 = rdf32(sp + 0x10);
    wrf32(r4 + 0x08, fr3);
    fr3 = rdf32(sp + 0x04);
    wrf32(r4 + 0x0c, fr3);
    wrf32(sp + 0x28, fr4);
    wrf32(sp + 0x2c, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    call_583a6(sp, sp + 0x34, sp + 0x2c, param_r6, 0xff000000u);

    /* 8c0153de..8c015410 */
    fr5 = rdf32(sp + 0x20);
    r4 = sp + 0x34;
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x10);
    fr4 = 0.0f;
    wrf32(r4 + 0x04, fr2);
    fr3 = rdf32(sp + 0x0c);
    wrf32(r4 + 0x08, fr3);
    fr3 = rdf32(sp + 0x08);
    wrf32(r4 + 0x0c, fr3);
    wrf32(sp + 0x2c, fr4);
    wrf32(sp + 0x30, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    call_583a6(sp, sp + 0x38, sp + 0x30, param_r6, 0xff000000u);

    /* 8c01541c..8c015452 */
    fr4 = rdf32(sp + 0x24);
    fr5 = rdf32(sp + 0x20);
    r4 = sp + 0x38;
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x1c);
    wrf32(r4 + 0x04, fr2);
    fr3 = rdf32(sp + 0x10);
    wrf32(r4 + 0x08, fr3);
    fr3 = rdf32(sp + 0x0c);
    wrf32(r4 + 0x0c, fr3);
    wrf32(sp + 0x30, fr5);
    wrf32(sp + 0x34, fr4);
    sp -= 4;
    wr32(sp, 0xf0000000u);
    call_583a6(sp, sp + 0x3c, sp + 0x34, param_r6, 0xff000000u);

    /* 8c01545e: add #0x10,r15 restores r15 to the frame base; the epilogue follows and returns 1 */
    return 1;
}
