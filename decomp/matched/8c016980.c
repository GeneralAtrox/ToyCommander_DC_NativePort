#include "tc_rt.h"

/* Call arguments: r4..r7 and fr4..fr11 as the original sets them, and the
 * stack words @(0..28,r15) at the call. */
static void set_args(TcArgs *a, u32 r4v, u32 r5v, u32 r6v, u32 r7v,
                     f32 fr4v, f32 fr5v, f32 fr6v, f32 fr7v, u32 sp)
{
    u32 i;

    a->r[0] = r4v;
    a->r[1] = r5v;
    a->r[2] = r6v;
    a->r[3] = r7v;
    a->fr[0] = fr4v;
    a->fr[1] = fr5v;
    a->fr[2] = fr6v;
    a->fr[3] = fr7v;
    for (i = 4; i < 8; i++) {
        a->fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c016980(s32 param_3, u32 param_4, s32 param_5, s32 param_6, s32 param_7)
{
    TcArgs a;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u, r4, r5, r6, r7;
    u32 r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u, r15;
    f32 fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;

    /* The stack argument is read from memory at @(0x18,r15) below; the
     * register copy is not used. */
    (void)param_7;

    r4 = (u32)param_3;
    r5 = param_4;
    r6 = (u32)param_5;
    r7 = (u32)param_6;
    r15 = 0x8cffe000u;

    /* Prologue: push r13, r12, r11, r10, PR. The entry values of these are
     * not visible through tc_rt, so they are stored as 0. */
    r15 -= 4u;
    wr32(r15, 0u);
    r15 -= 4u;
    wr32(r15, 0u);
    r15 -= 4u;
    wr32(r15, 0u);
    r15 -= 4u;
    wr32(r15, 0u);
    r15 -= 4u;
    wr32(r15, 0u);
    r15 -= 4u;

    r11 = 0x8c0c78a0u;
    r13 = r4;
    r0 = 0xf8u;
    wr32(r15, r7);
    r4 = rd32(r11);
    r3 = rd32(r4 + r0);
    r0 += 4u;
    r2 = rd32(r4 + r0);
    if (r2 != r3) {
        goto L_8c0169a4;
    }
    goto L_8c016c0c;

L_8c0169a4:
    r0 = 0xf4u;
    r3 = rd32(r4 + r0);
    r12 = 0u;
    if (r3 == 0u) {
        goto L_8c0169b4;
    }
    r10 = rd32(r4 + r0);
    wr32(r4 + r0, r12);
    goto L_8c0169d8;

L_8c0169b4:
    r0 = 0xecu;
    r10 = rd32(r4 + r0);
    r0 += 0xcu;
    r3 = rd32(r4 + r0);
    r7 = r12;
    if ((s32)r3 <= 0) {
        goto L_8c0169d8;
    }

L_8c0169c2:
    r0 = 0x1b4u;
    r1 = rd32(r10 + r0);
    if (r1 == 0u) {
        goto L_8c0169d8;
    }
    r0 = 0xf8u;
    r7 += 1u;
    r3 = 0x248u;
    r2 = rd32(r4 + r0);
    r10 += r3;
    if ((s32)r7 < (s32)r2) {
        goto L_8c0169c2;
    }

L_8c0169d8:
    r0 = 0xf0u;
    r1 = rd32(r11);
    r4 = 0x8c0a40c8u;
    r3 = rd32(r1 + r0);
    r0 = 0x244u;
    wr32(r10 + r0, r3);
    r3 = 13u;
    r0 = 0xf0u;
    r2 = rd32(r11);
    wr32(r2 + r0, r10);
    r0 = 0x1b4u;
    wr32(r10 + r0, r3);
    r0 += 4u;
    r3 = rd32(r4);
    r3 += 1u;
    wr32(r4, r3);
    r3 -= 1u;
    wr32(r10 + r0, r3);
    r0 += 4u;
    wr32(r10 + r0, r13);
    r0 += 0x10u;
    wr32(r10 + r0, r12);
    r0 += 0x54u;
    wr32(r10 + r0, r5);
    r0 -= 8u;
    r3 = rd32(r6 + 0x18u);
    wr32(r10 + r0, r3);
    r0 += 4u;
    r2 = rd32(r6 + 0x10u);
    wr32(r10 + r0, r2);
    r0 = 0xf4u;
    wr32(r10 + r0, r12);
    r0 = 0x1c8u;
    r3 = 0xffffffffu;
    r2 = 5u;
    r5 = 0x140u;
    wr32(r10 + r0, r3);
    r0 = 0xf8u;
    r5 += r10;
    r3 = 0x8c043a14u;
    r4 = r5;
    wr32(r10 + r0, r2);
    r0 += 4u;
    wr32(r10 + r0, r10);
    r0 += 0x1cu;
    wr32(r10 + r0, r10);
    r0 += 0x34u;
    r4 += 8u;
    fr4 = 0.0f;
    r2 = 0x8c044190u;
    wr32(r10 + r0, r3);
    r0 += 4u;
    wr32(r10 + r0, r2);
    wrf32(r5, fr4);
    wrf32(r4, fr4);
    r4 -= 4u;
    wrf32(r4, fr4);
    r4 = 0x11cu;
    fr4 = 1.0f;
    r4 += r10;

    set_args(&a, r4, r5, r6, r7, fr4, fr5, fr6, fr7, r15);
    (void)tc_call(0x8c0622f6u, &a);

    r0 = 0x240u;
    r3 = 0x8c0a40bcu;
    wr32(r10 + r0, r12);
    r0 = 0xe0u;
    r2 = 0xe8u;
    wr32(r10 + r0, r12);
    r0 += 4u;
    r2 += r10;
    wr32(r10 + r0, r12);
    r1 = rd32(r3);
    r0 = rd32(r3 + 4u);
    wr32(r2, r1);
    wr32(r2 + 4u, r0);
    r1 = rd32(r3 + 8u);
    r0 = 0xfcu;
    wr32(r2 + 8u, r1);
    r2 = rd32(r11);
    r1 = rd32(r2 + r0);
    r1 += 1u;
    wr32(r2 + r0, r1);
    r0 = 0x218u;
    r4 = rd32(r10 + r0);

    set_args(&a, r4, r5, r6, r7, fr4, fr5, fr6, fr7, r15);
    r0 = tc_call(0x8c0393dcu, &a);
    if (r0 == 2u) {
        goto L_8c016acc;
    }
    if (r0 == 3u) {
        goto L_8c016b22;
    }
    if (r0 == 4u) {
        goto L_8c016b6c;
    }
    goto L_8c016bc0;

L_8c016acc:
    r0 = 0x1b4u;
    r3 = 0x60u;
    r2 = rd32(r10 + r0);
    r2 |= r3;
    wr32(r10 + r0, r2);
    r1 = rd32(r15);
    if (r1 == 0u) {
        goto L_8c016aee;
    }
    r0 = 0x1b4u;
    r2 = 0x400u;
    r1 = rd32(r10 + r0);
    r1 |= r2;
    wr32(r10 + r0, r1);
    r1 = 0x1c0u;
    r0 = rd32(r15);
    r1 += r10;
    wr32(r1, r0);

L_8c016aee:
    r0 = 0x64u;
    r0 = rd32(r13 + r0);
    if ((r0 & 1u) == 0u) {
        goto L_8c016b1c;
    }
    r0 = 0x10cu;
    r4 = rd32(r13 + r0);
    r0 += 0x34u;
    r4 = rd32(r4 + r0);
    if (r4 == 0u) {
        goto L_8c016b08;
    }
    r0 = 0x1c4u;
    wr32(r10 + r0, r4);
    goto L_8c016bc0;

L_8c016b08:
    r0 = 0x1b4u;
    r3 = 0xfffffbffu;
    r2 = rd32(r10 + r0);
    r2 &= r3;
    wr32(r10 + r0, r2);
    r0 += 0xcu;
    wr32(r10 + r0, r12);
    r0 += 4u;
    wr32(r10 + r0, r12);
    goto L_8c016bc0;

L_8c016b1c:
    r0 = 0x1c4u;
    wr32(r10 + r0, r12);
    goto L_8c016bc0;

L_8c016b22:
    r0 = 0x1b4u;
    r3 = 0x80u;
    r2 = rd32(r10 + r0);
    r2 |= r3;
    wr32(r10 + r0, r2);
    r0 += 0x68u;
    r2 = 0x8c0396c8u;
    r5 = rd32(r10 + r0);
    r0 -= 4u;
    r4 = rd32(r10 + r0);

    set_args(&a, r4, r5, r6, r7, fr4, fr5, fr6, fr7, r15);
    r0 = tc_call(0x8c0396c8u, &a);
    if (r0 == 0u) {
        goto L_8c016bc0;
    }
    r0 = 0x1b4u;
    r3 = 0x20u;
    r2 = rd32(r10 + r0);
    r2 |= r3;
    wr32(r10 + r0, r2);
    r0 = 0xdcu;
    r2 = 0x8c034758u;
    wr32(r10 + r0, r10);
    r0 += 4u;
    wr32(r10 + r0, r2);
    goto L_8c016bc0;

L_8c016b6c:
    r0 = 0x100u;
    r3 = 7u;
    r1 = rd32(r13 + r0);
    r2 = rd32(r1);
    if ((s32)r2 < (s32)r3) {
        goto L_8c016b90;
    }
    r0 = 0x10cu;
    r2 = 0xd8u;
    r4 = rd32(r13 + r0);
    r1 = 0xe8u;
    r2 += r4;
    r3 = rd32(r2);
    r1 += r10;
    r0 = rd32(r2 + 4u);
    wr32(r1, r3);
    wr32(r1 + 4u, r0);
    r3 = rd32(r2 + 8u);
    wr32(r1 + 8u, r3);

L_8c016b90:
    r0 = 0xf8u;
    r2 = 0u;
    r4 = rd32(r11);
    r3 = rd32(r4 + r0);
    r0 += 8u;
    r1 = rd32(r4 + r0);
    /* cmp/gt r3,r2 sets T = (0 > r3); addc r2,r3 adds T; shar r3. */
    if ((s32)r3 < 0) {
        r3 += 1u;
    }
    r3 = (u32)((s32)r3 >> 1);
    if ((s32)r1 < (s32)r3) {
        goto L_8c016baa;
    }
    set_args(&a, r4, r5, r6, r7, fr4, fr5, fr6, fr7, r15);
    (void)tc_call(0x8c016890u, &a);

L_8c016baa:
    r0 = 0x1b4u;
    r3 = 0x100u;
    r2 = rd32(r10 + r0);
    r2 |= r3;
    wr32(r10 + r0, r2);
    r1 = rd32(r11);
    r0 = r3;
    r2 = rd32(r1 + r0);
    r2 += 1u;
    wr32(r1 + r0, r2);

L_8c016bc0:
    r0 = 0xe0u;
    r3 = rd32(r10 + r0);
    if (r3 == 0u) {
        goto L_8c016bfa;
    }
    r0 = 0x100u;
    r2 = 7u;
    r3 = rd32(r13 + r0);
    r1 = rd32(r3);
    if ((s32)r1 < (s32)r2) {
        goto L_8c016bfa;
    }
    r0 = 0x10cu;
    r5 = 0xd8u;
    r4 = rd32(r13 + r0);
    r0 -= 0x28u;
    r6 = 0xe8u;
    r5 += r4;
    fr7 = rdf32(r4 + r0);
    fr5 = rdf32(r5);
    r5 += 4u;
    r6 += r10;
    r4 = r6;
    r4 += 8u;
    fr6 = rdf32(r5);
    r5 += 4u;
    fr5 = fr5 * fr7;
    fr4 = rdf32(r5);
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r4, fr4);
    r4 -= 4u;
    wrf32(r4, fr6);
    wrf32(r6, fr5);

L_8c016bfa:
    r2 = rd32(r15 + 0x18u);
    if (r2 == 0u) {
        goto L_8c016c0c;
    }
    r0 = 0x1b4u;
    r2 = rd32(r10 + r0);
    r3 = r0 + 0x4cu;
    r2 |= r3;
    wr32(r10 + r0, r2);

L_8c016c0c:
    /* Epilogue: pops only restore the caller's registers, which are not observable here. */
    return 0u;
}
