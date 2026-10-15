#include "tc_rt.h"

/* fabs: clears the sign bit (-0 gives +0, other values keep their bits). */
static f32 s_fabs(f32 x)
{
    if (x == 0.0f) {
        return 0.0f;
    }
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

void fn_8c07e4be(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    u32 r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    u32 r15 = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    f32 fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;

    /* prologue: frame of 152 bytes below the saved registers (28 bytes). */
    r15 = 0x8cffe000u - 28u - 152u;
    r0 = 0xcu;
    r8 = param_r4;
    r9 = param_r6;
    r6 = r9;
    r5 = param_r5;
    wr32(r15, r5);
    fr4 = param_fr4;
    wrf32(r15 + r0, fr4);
    r0 = 0x18u;
    r7 = param_r7;
    wr32(r15 + 4u, r7);
    fr5 = param_fr5;
    wrf32(r15 + r0, fr5);
    r0 = 0x1cu;
    fr6 = param_fr6;
    wrf32(r15 + r0, fr6);
    r4 = rd32(r15 + 4u);
    fr7 = rdf32(r6);
    r6 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr8 = fr8 - fr7;
    fr4 = rdf32(r6);
    r6 = r9;
    fr5 = rdf32(r4);
    fr9 = fr9 - fr6;
    r7 = 0x80u;
    r7 = r7 + r15;
    fr5 = fr5 - fr4;
    r5 = r7;
    r5 += 8u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r7 = r15;
    r4 = rd32(r15);
    r7 += 0x68u;
    fr8 = rdf32(r4);
    r4 += 4u;
    r5 = r7;
    fr6 = rdf32(r6);
    r6 += 4u;
    r5 += 8u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr8 = fr8 - fr6;
    fr5 = rdf32(r4);
    r4 = r15;
    fr4 = rdf32(r6);
    fr9 = fr9 - fr7;
    r4 += 0x68u;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    r5 = 0x80u;
    wrf32(r7, fr8);
    r7 = r15;
    fr10 = rdf32(r4);
    r4 += 4u;
    r5 = r5 + r15;
    fr6 = rdf32(r5);
    r5 += 4u;
    r7 += 0x74u;
    fr9 = rdf32(r4);
    r4 += 4u;
    r6 = r7;
    fr7 = rdf32(r5);
    r5 += 4u;
    r6 += 8u;
    fr5 = rdf32(r4);
    fr4 = rdf32(r5);
    fr2 = fr5;
    fr2 = fr2 * fr7;
    fr3 = fr9;
    fr3 = fr3 * fr4;
    fr8 = fr3;
    fr9 = fr9 * fr6;
    fr3 = fr10;
    fr10 = fr10 * fr7;
    fr3 = fr3 * fr4;
    r0 = 0xcu;
    fr5 = fr5 * fr6;
    r11 = 0x8c0612e4u;
    fr8 = fr8 - fr2;
    r10 = 0x8c0612f4u;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    r4 = r15;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r6 -= 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    fr3 = rdf32(r15 + r0);
    r0 = 0x10u;
    fr3 = -fr3;
    wrf32(r15 + r0, fr3);

    /* call 0x8c0612e4 (argument r4 = sp+0x74) */
    r4 = r15 + 0x74u;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        fr0 = tc_callf(r11, &a);
    }

    r0 = 0x8c07e650u;
    fr3 = rdf32(r0);
    if (!(fr3 > fr0)) {
        goto L658;
    }

    /* path A: call 0x8c0612f4 (r4 = sp+0x74, r5 = sp+0x80) */
    r5 = 0x80u;
    r4 = r15;
    r5 = r5 + r15;
    r4 = r15 + 0x74u;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        (void)tc_call(r10, &a);
    }

    r4 = rd32(r15);
    r7 = r15;
    r6 = rd32(r15 + 4u);
    r7 += 0x20u;
    fr9 = rdf32(r4);
    r4 += 4u;
    r5 = r7;
    fr6 = rdf32(r6);
    r6 += 4u;
    r5 += 8u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr9 = fr9 - fr6;
    fr5 = rdf32(r4);
    r4 = r15;
    fr4 = rdf32(r6);
    fr8 = fr8 - fr7;
    r2 = 0x8c0612ccu;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    r5 = r15;
    wrf32(r7, fr9);
    r5 += 0x68u;

    /* call 0x8c0612cc (r4 = sp+0x74, r5 = sp+0x68) */
    r4 = r15 + 0x74u;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        fr0 = tc_callf(r2, &a);
    }

    r5 = r15;
    r3 = 0x8c0612ccu;
    r0 = 0x14u;
    r4 = r15;
    wrf32(r15 + r0, fr0);
    r5 += 0x20u;

    /* call 0x8c0612cc (r4 = sp+0x74, r5 = sp+0x20) */
    r4 = r15 + 0x74u;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        fr0 = tc_callf(r3, &a);
    }

    r0 = 0x14u;
    fr2 = fr0;
    fr3 = rdf32(r15 + r0);
    fr2 = s_fabs(fr2);
    fr3 = s_fabs(fr3);
    fr8 = fr0;
    if (!(fr3 > fr2)) {
        goto L618;
    }

    /* path B (|sp+0x14| > |fr0|) */
    r4 = r15;
    r4 = r15 + 0x74u;
    fr7 = rdf32(r4);
    r4 += 4u;
    r0 = 0xcu;
    r6 = r8;
    r6 += 0xcu;
    fr5 = rdf32(r4);
    r4 += 4u;
    r5 = r6;
    r5 += 8u;
    fr7 = -fr7;
    fr4 = rdf32(r4);
    fr5 = -fr5;
    fr4 = -fr4;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr7);
    r2 = rd32(r15 + 4u);
    r3 = rd32(r2);
    r1 = rd32(r2 + 4u);
    wr32(r8, r3);
    wr32(r8 + 4u, r1);
    r3 = rd32(r2 + 8u);
    wr32(r8 + 8u, r3);
    fr3 = rdf32(r15 + r0);
    r0 = 0x18u;
    fr8 = fr8 - fr3;
    wrf32(r8 + r0, fr8);
    goto L9f4;

L618:
    /* path C */
    r2 = r15 + 0x74u;
    r3 = rd32(r2);
    r1 = rd32(r2 + 4u);
    wr32(r8 + 0xcu, r3);
    wr32(r8 + 0x10u, r1);
    r3 = rd32(r2 + 8u);
    wr32(r8 + 0x14u, r3);
    r0 = rd32(r9);
    r3 = rd32(r9 + 4u);
    wr32(r8, r0);
    wr32(r8 + 4u, r3);
    r0 = rd32(r9 + 8u);
    wr32(r8 + 8u, r0);
    r0 = 0x14u;
    fr3 = rdf32(r15 + r0);
    r0 = 0x10u;
    fr2 = rdf32(r15 + r0);
    r0 = 0x18u;
    fr2 = fr2 - fr3;
    wrf32(r8 + r0, fr2);
    goto L9f4;

L658:
    /* path D: call 0x8c0612f4 (r4 = r5 = sp+0x8c) */
    r5 = 0x80u;
    r4 = r15;
    r4 += 0x74u;
    r7 = 0x8cu;
    r5 = r5 + r15;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r5);
    r5 += 4u;
    r7 = r7 + r15;
    fr10 = rdf32(r4);
    r4 += 4u;
    r6 = r7;
    fr6 = rdf32(r5);
    r5 += 4u;
    r6 += 8u;
    fr3 = fr10;
    fr10 = fr10 * fr7;
    fr4 = rdf32(r5);
    fr5 = rdf32(r4);
    fr3 = fr3 * fr4;
    r5 = 0x8cu;
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr9;
    fr9 = fr9 * fr6;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr9;
    fr4 = fr4 - fr10;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r6 -= 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    r4 = 0x8cu;
    r5 = r5 + r15;
    r4 = r4 + r15;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        (void)tc_call(r10, &a);
    }

    r4 = 0x8cu;
    r0 = 0x18u;
    fr7 = rdf32(r15 + r0);
    r12 = r15;
    r4 = r4 + r15;
    fr5 = rdf32(r4);
    r4 += 4u;
    r12 += 0x38u;
    r6 = r12;
    r5 = r12;
    fr6 = rdf32(r4);
    r4 += 4u;
    fr5 = fr5 * fr7;
    r5 += 8u;
    fr4 = rdf32(r4);
    fr6 = fr6 * fr7;
    r4 = 0x8cu;
    r0 = 0x1cu;
    fr4 = fr4 * fr7;
    r4 = r4 + r15;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr5);
    r6 += 0xcu;
    fr5 = rdf32(r4);
    r4 += 4u;
    r5 = r6;
    fr7 = rdf32(r15 + r0);
    r5 += 8u;
    fr6 = rdf32(r4);
    r4 += 4u;
    fr5 = fr5 * fr7;
    fr4 = rdf32(r4);
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r5, fr4);
    r4 = r9;
    r5 -= 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr5);
    r6 = r12;
    fr8 = rdf32(r4);
    r4 += 4u;
    r7 = r12;
    fr7 = rdf32(r6);
    r6 += 4u;
    r7 += 0x18u;
    fr9 = rdf32(r4);
    r4 += 4u;
    r5 = r7;
    fr6 = rdf32(r6);
    r6 += 4u;
    r5 += 8u;
    fr5 = rdf32(r4);
    fr8 = fr8 - fr7;
    fr4 = rdf32(r6);
    fr9 = fr9 - fr6;
    r6 = r12;
    r6 += 0xcu;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r7 = r12;
    r4 = rd32(r15 + 4u);
    r7 += 0x24u;
    fr7 = rdf32(r6);
    r6 += 4u;
    r5 = r7;
    fr9 = rdf32(r4);
    r4 += 4u;
    r5 += 8u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr8 = fr8 - fr6;
    fr9 = fr9 - fr7;
    r4 = r9;
    fr5 = fr5 - fr4;
    r6 = r12;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    r5 = r12;
    wrf32(r7, fr9);
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r5);
    r5 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r5);
    r5 += 4u;
    fr7 = fr7 + fr9;
    fr4 = rdf32(r4);
    fr5 = rdf32(r5);
    fr6 = fr6 + fr8;
    fr5 = fr5 + fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr7);
    r6 += 0xcu;
    r4 = rd32(r15 + 4u);
    r5 = r6;
    fr6 = rdf32(r5);
    r5 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r5);
    r5 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = fr6 + fr9;
    fr5 = rdf32(r5);
    fr4 = rdf32(r4);
    fr5 = fr5 + fr4;
    r7 = r12;
    fr7 = fr7 + fr8;
    r13 = 0x8c07f5c0u;
    r7 += 0x18u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr7);
    wrf32(r6, fr6);
    r6 = r12;
    r5 = rd32(r15);

    /* call 0x8c07f5c0 (r4 = r8, r5, r6 = sp+0x38, r7 = sp+0x50) */
    r4 = r8;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        (void)tc_call(r13, &a);
    }

    r6 = rd32(r15);
    r4 = r8;
    fr8 = rdf32(r4);
    r4 += 4u;
    r7 = r8;
    fr6 = rdf32(r6);
    r6 += 4u;
    r7 += 0xcu;
    fr9 = rdf32(r4);
    r4 += 4u;
    r5 = r7;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr8 = fr8 - fr6;
    fr5 = rdf32(r4);
    r5 += 8u;
    fr4 = rdf32(r6);
    fr9 = fr9 - fr7;
    r4 = r8;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);

    /* call 0x8c0612e4 (r4 = r8 + 0xc) */
    r4 = r8 + 0xcu;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        fr0 = tc_callf(r11, &a);
    }

    r6 = r12;
    r7 = r12;
    r0 = 0x18u;
    r4 = 0x80u;
    r6 += 0x18u;
    wrf32(r8 + r0, fr0);
    r5 = rd32(r15);
    r7 += 0x24u;

    /* call 0x8c07f5c0 (r4 = sp+0x80, r5, r6 = sp+0x50, r7 = sp+0x5c) */
    r4 = r15 + 0x80u;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        (void)tc_call(r13, &a);
    }

    r4 = 0x80u;
    r5 = r15;
    r6 = rd32(r15);
    r7 = r15;
    r7 += 0x2cu;
    r4 = r4 + r15;
    r5 = r7;
    fr7 = rdf32(r6);
    r6 += 4u;
    r5 += 8u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr8 = fr8 - fr7;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);
    fr9 = fr9 - fr6;
    r4 = r15;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);

    /* call 0x8c0612e4 (r4 = sp+0x2c) */
    r4 = r15 + 0x2cu;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        fr0 = tc_callf(r11, &a);
    }

    r0 = 0x18u;
    fr4 = fr0;
    fr3 = rdf32(r8 + r0);
    r7 = r12;
    if (!(fr3 > fr4)) {
        goto L812;
    }

    /* L7ee: store the sp+0x2c vector into the output */
    r2 = r15;
    r2 += 0x2cu;
    r3 = rd32(r2);
    r0 = 0x80u;
    r1 = rd32(r2 + 4u);
    wr32(r8 + 0xcu, r3);
    r0 = r0 + r15;
    wr32(r8 + 0x10u, r1);
    r3 = rd32(r2 + 8u);
    wr32(r8 + 0x14u, r3);
    r3 = rd32(r0);
    r2 = rd32(r0 + 4u);
    wr32(r8, r3);
    wr32(r8 + 4u, r2);
    r3 = rd32(r0 + 8u);
    r0 = 0x18u;
    wr32(r8 + 8u, r3);
    wrf32(r8 + r0, fr4);

L812:
    r7 += 0xcu;

    /* L820: call 0x8c07f5c0 (r4 = sp+0x80, r5, r6 = sp+0x5c, r7 = sp+0x44) */
    r5 = rd32(r15);
    r6 = r12;
    r4 = 0x80u;
    r6 += 0x24u;
    r4 = r15 + 0x80u;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        (void)tc_call(r13, &a);
    }

    r4 = 0x80u;
    r7 = r15;
    r6 = rd32(r15);
    r7 += 0x2cu;
    r4 = r4 + r15;
    r5 = r7;
    fr7 = rdf32(r6);
    r6 += 4u;
    r5 += 8u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr9 = fr9 - fr7;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);
    fr8 = fr8 - fr6;
    r4 = r15;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);

    /* call 0x8c0612e4 (r4 = sp+0x2c) */
    r4 = r15 + 0x2cu;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        fr0 = tc_callf(r11, &a);
    }

    r0 = 0x18u;
    fr4 = fr0;
    fr3 = rdf32(r8 + r0);
    r7 = r12;
    if (!(fr3 > fr4)) {
        goto L888;
    }

    /* L864 */
    r2 = r15;
    r2 += 0x2cu;
    r3 = rd32(r2);
    r0 = 0x80u;
    r1 = rd32(r2 + 4u);
    wr32(r8 + 0xcu, r3);
    r0 = r0 + r15;
    wr32(r8 + 0x10u, r1);
    r3 = rd32(r2 + 8u);
    wr32(r8 + 0x14u, r3);
    r3 = rd32(r0);
    r2 = rd32(r0 + 4u);
    wr32(r8, r3);
    wr32(r8 + 4u, r2);
    r3 = rd32(r0 + 8u);
    r0 = 0x18u;
    wr32(r8 + 8u, r3);
    wrf32(r8 + r0, fr4);

L888:
    /* call 0x8c07f5c0 (r4 = sp+0x80, r5, r6 = sp+0x44, r7 = sp+0x38) */
    r5 = rd32(r15);
    r6 = r12;
    r4 = 0x80u;
    r6 += 0xcu;
    r4 = r15 + 0x80u;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        (void)tc_call(r13, &a);
    }

    r4 = 0x80u;
    r7 = r15;
    r6 = rd32(r15);
    r7 += 0x2cu;
    r4 = r4 + r15;
    r5 = r7;
    fr6 = rdf32(r6);
    r6 += 4u;
    r5 += 8u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr8 = fr8 - fr6;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);
    fr9 = fr9 - fr7;
    r4 = r15;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);

    /* call 0x8c0612e4 (r4 = sp+0x2c) */
    r4 = r15 + 0x2cu;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        fr0 = tc_callf(r11, &a);
    }

    r0 = 0x18u;
    fr4 = fr0;
    fr3 = rdf32(r8 + r0);
    if (!(fr3 > fr4)) {
        goto L8ee;
    }

    /* L8ca */
    r2 = r15;
    r2 += 0x2cu;
    r3 = rd32(r2);
    r0 = 0x80u;
    r1 = rd32(r2 + 4u);
    wr32(r8 + 0xcu, r3);
    r0 = r0 + r15;
    wr32(r8 + 0x10u, r1);
    r3 = rd32(r2 + 8u);
    wr32(r8 + 0x14u, r3);
    r3 = rd32(r0);
    r2 = rd32(r0 + 4u);
    wr32(r8, r3);
    wr32(r8 + 4u, r2);
    r3 = rd32(r0 + 8u);
    r0 = 0x18u;
    wr32(r8 + 8u, r3);
    wrf32(r8 + r0, fr4);

L8ee:
    r0 = 0x8c07e930u;
    fr3 = rdf32(r0);
    r0 = 0x18u;
    fr2 = rdf32(r8 + r0);
    if (!(fr2 > fr3)) {
        goto L934;
    }

    /* L8fa: normalise the vector at r8+0xc and store it */
    fr2 = rdf32(r8 + r0);
    r0 = 0x8u;
    r4 = r8;
    r4 += 0xcu;
    fr2 = sh4_fsrra(fr2);
    r6 = r8;
    r6 += 0xcu;
    r5 = r6;
    r5 += 8u;
    wrf32(r15 + r0, fr2);
    r0 = 0x18u;
    fr1 = rdf32(r8 + r0);
    fr1 = fr1 * fr2;
    wrf32(r8 + r0, fr1);
    r0 = 0x8u;
    fr6 = rdf32(r4);
    r4 += 4u;
    fr2 = rdf32(r15 + r0);
    fr5 = rdf32(r4);
    r4 += 4u;
    fr6 = fr6 * fr2;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr2;
    fr4 = fr4 * fr2;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    goto L994;

L934:
    /* L934: zero the value at r8+0x18 and build the cross-style vector */
    r4 = r9;
    r7 = r8;
    r7 += 0xcu;
    fr2 = 0.0f;
    r5 = r7;
    r5 += 8u;
    wrf32(r8 + r0, fr2);
    r0 = 0x8c07eaccu;
    r6 = rd32(r15 + 4u);
    fr9 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr9 = fr9 + fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr8 = fr8 + fr7;
    r4 = 0x80u;
    r6 = r8;
    fr5 = fr5 + fr4;
    r6 += 0xcu;
    r4 = r15 + 0x80u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    r7 = r8;
    fr8 = rdf32(r4);
    r4 += 4u;
    r7 += 0xcu;
    r5 = r7;
    fr10 = rdf32(r0);
    fr9 = rdf32(r4);
    r4 += 4u;
    r5 += 8u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr5 = rdf32(r4);
    r4 = r8;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr0 = fr10;
    fr8 = fr8 + fr0 * fr7;
    fr4 = rdf32(r6);
    fr9 = fr9 + fr0 * fr6;
    fr5 = fr5 + fr0 * fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    r5 = r8;
    r5 += 0xcu;
    wrf32(r7, fr8);

    /* call 0x8c0612f4 (r4 = r5 = sp... = r8 + 0xc) */
    r4 = r8 + 0xcu;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        (void)tc_call(r10, &a);
    }

L994:
    /* tail: push two stack arguments and call 0x8c07f350 */
    r2 = r15;
    r3 = r12;
    r2 += 0x74u;
    r6 = r12;
    r3 += 0x18u;
    r15 -= 4u;
    wr32(r15, r2);
    r15 -= 4u;
    wr32(r15, r3);
    r7 = r12;
    r3 = 0x8c07f350u;
    r5 = r12;
    r7 += 0x24u;
    r6 += 0xcu;
    {
        TcArgs a = {0};
        a.r[0] = rd32(r15 + 8u);
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        r0 = tc_call(r3, &a);
    }
    r15 += 8u;
    if (r0 == 0u) {
        goto L9e6;
    }

    /* L9b6 */
    r4 = r8;
    r4 += 0xcu;
    r0 = 0x18u;
    r6 = r8;
    fr3 = rdf32(r8 + r0);
    r0 = 0x10u;
    fr2 = rdf32(r15 + r0);
    r6 += 0xcu;
    r5 = r6;
    r5 += 8u;
    fr2 = fr2 - fr3;
    r0 = 0x18u;
    wrf32(r8 + r0, fr2);
    fr6 = rdf32(r4);
    r4 += 4u;
    fr5 = rdf32(r4);
    r4 += 4u;
    fr6 = -fr6;
    fr7 = rdf32(r4);
    fr5 = -fr5;
    fr4 = fr7;
    fr4 = -fr4;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    goto L9f4;

L9e6:
    /* L9e6 */
    r1 = r15;
    r1 += 0xcu;
    r0 = 0x18u;
    fr3 = rdf32(r1);
    fr2 = rdf32(r8 + r0);
    fr2 = fr2 - fr3;
    wrf32(r8 + r0, fr2);

L9f4:
    /* epilogue: release the frame (register restores are not modelled) */
    r1 = 0x98u;
    r15 += r1;
    return;
}
