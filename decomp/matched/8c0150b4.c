#include "tc_rt.h"

/* Builds the argument block for a call. s[0..7] are the words at sp (r15 at the call). */
static void set_args(TcArgs *args, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7,
                     f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8)
{
    u32 i;

    args->r[0] = r4;
    args->r[1] = r5;
    args->r[2] = r6;
    args->r[3] = r7;
    args->fr[0] = fr4;
    args->fr[1] = fr5;
    args->fr[2] = fr6;
    args->fr[3] = fr7;
    args->fr[4] = fr8;
    args->fr[5] = 0.0f;
    args->fr[6] = 0.0f;
    args->fr[7] = 0.0f;
    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c0150b4(u32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    TcArgs args;
    u32 r3;
    u32 r4 = param_r4;
    u32 r5 = (u32)param_r5;
    u32 r6 = param_r6;
    u32 r7 = 0;
    u32 r10 = 0xe0000000u;
    u32 r12 = param_r6;
    u32 r13 = 0xff000000u;
    /* entry r15 is 0x8cffe000; the prologue pushes 5 words and subtracts 0x64 */
    u32 r15 = 0x8cffdf88u;
    f32 fr2;
    f32 fr3;
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;
    u8 b;

    /* 8c0150c0..8c0150d4: spill the float arguments to the frame */
    wrf32(r15 + 0x38, param_fr4);
    wrf32(r15 + 0x3c, param_fr5);
    wrf32(r15 + 0x34, param_fr6);
    wrf32(r15 + 0x40, param_fr7);
    wrf32(r15 + 0x00, param_fr8);

    /* 8c0150d6..8c0150e4: flags |= 8, then store r5 (delay slot runs on both paths) */
    wr8(r4, (u8)(rd8(r4) | 0x8));
    wr32(r4 + 0xc, r5);
    if (r5 == 0) {
        r6 = 0;
    } else {
        r6 = rd32(r5 + 0x34);
    }

    /* 8c0150e6..8c0150f8 */
    if (r6 == 0) {
        b = (u8)(rd8(r4 + 0xa) | 0x8);
    } else {
        b = (u8)(rd8(r4 + 0xa) & 0xf7);
    }
    fr4 = 1.0f;
    fr5 = 1.0f;
    wr8(r4 + 0xa, b);

    /* 8c0150fa..8c01510c: fadd in the delay slot runs on both paths */
    fr4 = fr4 + fr4;
    if ((rd8(r4 + 0xa) & 0x4) == 0) {
        wrf32(r15 + 0x48, fr5);
    } else {
        wrf32(r15 + 0x48, fr4);
    }

    /* 8c015110..8c015122 */
    if ((rd8(r4 + 0xa) & 0x2) == 0) {
        wrf32(r15 + 0x44, fr5);
    } else {
        wrf32(r15 + 0x44, fr4);
    }

    /* 8c015124: jsr 8c0553fc (only r4 is compared for this callee) */
    set_args(&args, r15, r4, r5, r6, r7, fr4, fr5, param_fr6, param_fr7, param_fr8);
    (void)tc_call(0x8c0553fcu, &args);

    /* 8c01512a..8c015132 */
    fr3 = rdf32(r15 + 0x00);
    wrf32(r15 + 0x08, fr3);
    r4 = r15 + 0x54;

    /* 8c015134..8c015168: first vector at r4 = frame+0x54 */
    fr3 = rdf32(r15 + 0x3c);
    wrf32(r15 + 0x0c, fr3);
    fr3 = rdf32(r15 + 0x38);
    r6 = r12;
    r7 = r13;
    fr5 = 0.0f;
    wrf32(r15 + 0x10, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(r15 + 0x10);
    fr4 = 0.0f;
    wrf32(r4 + 0x4, fr2);
    fr3 = rdf32(r15 + 0x0c);
    wrf32(r4 + 0x8, fr3);
    fr3 = rdf32(r15 + 0x08);
    wrf32(r4 + 0xc, fr3);

    /* 8c01516e..8c015172 */
    wrf32(r15 + 0x4c, fr5);
    wrf32(r15 + 0x50, fr4);

    /* 8c015174..8c01517e: push r10, call 8c0583a6 */
    r15 -= 4;
    wr32(r15, r10);
    r5 = r15 + 0x50;
    r4 = r15 + 0x58;
    set_args(&args, r15, r4, r5, r6, r7, fr4, fr5, param_fr6, param_fr7, param_fr8);
    (void)tc_call(0x8c0583a6u, &args);

    /* 8c015182..8c0151cc */
    r4 = r15;
    fr5 = rdf32(r15 + 0x4c);
    fr3 = rdf32(r15 + 0x04);
    r4 = r4 + 0x58;
    fr4 = 0.0f;
    wrf32(r15 + 0x30, fr3);
    fr3 = rdf32(r15 + 0x40);
    r7 = r13;
    r6 = r12;
    wrf32(r15 + 0x08, fr3);
    fr3 = rdf32(r15 + 0x38);
    wrf32(r15 + 0x34, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(r15 + 0x34);
    wrf32(r4 + 0x4, fr2);
    fr3 = rdf32(r15 + 0x08);
    wrf32(r4 + 0x8, fr3);
    fr3 = rdf32(r15 + 0x30);
    wrf32(r4 + 0xc, fr3);
    wrf32(r15 + 0x50, fr5);
    wrf32(r15 + 0x54, fr4);

    /* 8c0151cc..8c01522a: push r10, call 8c0583a6 */
    r15 -= 4;
    wr32(r15, r10);
    r5 = r15 + 0x54;
    r4 = r15 + 0x5c;
    set_args(&args, r15, r4, r5, r6, r7, fr4, fr5, param_fr6, param_fr7, param_fr8);
    (void)tc_call(0x8c0583a6u, &args);

    /* 8c0151d8..8c015220 */
    r4 = r15;
    fr5 = rdf32(r15 + 0x4c);
    fr3 = rdf32(r15 + 0x08);
    r4 = r4 + 0x5c;
    fr4 = 0.0f;
    wrf32(r15 + 0x30, fr3);
    fr3 = rdf32(r15 + 0x48);
    r7 = r13;
    r6 = r12;
    wrf32(r15 + 0x2c, fr3);
    fr3 = rdf32(r15 + 0x40);
    wrf32(r15 + 0x28, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(r15 + 0x28);
    wrf32(r4 + 0x4, fr2);
    fr3 = rdf32(r15 + 0x2c);
    wrf32(r4 + 0x8, fr3);
    fr3 = rdf32(r15 + 0x30);
    wrf32(r4 + 0xc, fr3);
    wrf32(r15 + 0x54, fr4);
    wrf32(r15 + 0x58, fr5);

    /* 8c015222..8c01522c: push r10, call 8c0583a6 */
    r15 -= 4;
    wr32(r15, r10);
    r5 = r15 + 0x58;
    r4 = r15 + 0x60;
    set_args(&args, r15, r4, r5, r6, r7, fr4, fr5, param_fr6, param_fr7, param_fr8);
    (void)tc_call(0x8c0583a6u, &args);

    /* 8c01522e..8c015270 */
    r4 = r15;
    fr5 = rdf32(r15 + 0x50);
    fr4 = rdf32(r15 + 0x54);
    fr3 = rdf32(r15 + 0x0c);
    r4 = r4 + 0x60;
    r6 = r12;
    wrf32(r15 + 0x28, fr3);
    fr3 = rdf32(r15 + 0x4c);
    r7 = r13;
    wrf32(r15 + 0x24, fr3);
    fr3 = rdf32(r15 + 0x40);
    wrf32(r15 + 0x20, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(r15 + 0x20);
    wrf32(r4 + 0x4, fr2);
    fr3 = rdf32(r15 + 0x24);
    wrf32(r4 + 0x8, fr3);
    fr3 = rdf32(r15 + 0x28);
    r3 = 0xf0000000u;
    wrf32(r4 + 0xc, fr3);
    wrf32(r15 + 0x58, fr4);
    wrf32(r15 + 0x5c, fr5);

    /* 8c01527c..8c015286: push r3, call 8c0583a6 */
    r15 -= 4;
    wr32(r15, r3);
    r5 = r15 + 0x5c;
    r4 = r15 + 0x64;
    set_args(&args, r15, r4, r5, r6, r7, fr4, fr5, param_fr6, param_fr7, param_fr8);
    (void)tc_call(0x8c0583a6u, &args);
}
