#include "tc_rt.h"

/* Copies the stack words at sp..sp+28 into the callee's stack argument slots. */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c038620(u32 param_r4)
{
    /* Frame locals and the 8x8 count matrix live in guest memory at r15-relative addresses. */
    TcArgs args = { { 0u }, { 0.0f }, { 0u } };
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u, r4 = param_r4, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u, r15 = 0u;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    f32 fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;

    /* Prologue. The seven saved registers and PR are pushed below r15, but their entry
     * values are not visible to C, so those slots are not written. Then r15 -= 0x160. */
    r15 = 0x8cffe000u;
    r15 -= 7u * 4u;
    r15 -= 0x160u;
    r5 = 256u;
    r13 = r15 + 0x60u;
    r10 = r4;

    /* jsr 0x8c04eed8 (r4 = r13, r5 = 256). */
    args.r[0] = r13;
    args.r[1] = r5;
    args.r[2] = 0u;
    args.r[3] = 0u;
    fill_stack_args(&args, r15);
    (void)tc_call(0x8c04eed8u, &args);

    r0 = 0x64u;
    r2 = rd32(r10 + r0);
    r6 = 0u;
    r3 = r6;
    r4 = r6;
    if (r3 < r2) goto L652;
    goto L778;

L652:
    r2 = 0xc8u;
    r3 = r4;
    r3 <<= 2;
    r2 += r10;
    r3 += r2;
    r1 = rd32(r3);
    if (r1 != 0u) goto L666;
    goto L76a;

L666:
    r7 = r4;
    r3 = r10;
    r7 <<= 2;
    r3 += 0x68u;
    r7 <<= 2;
    r7 += r3;
    r5 = rd32(r7);
    r7 = rd32(r7 + 4u);
    if ((s32)r5 <= (s32)r7) goto L690;
    r0 = r7 << 5;
    r5 <<= 2;
    r0 += r13;
    r3 = rd32(r0 + r5);
    r3 += 1u;
    wr32(r0 + r5, r3);
    goto L6a4;

L690:
    r0 = r5 << 5;
    r7 <<= 2;
    r0 += r13;
    r3 = rd32(r0 + r7);
    r3 += 1u;
    wr32(r0 + r7, r3);

L6a4:
    r7 = r4;
    r3 = r10;
    r7 <<= 2;
    r3 += 0x68u;
    r7 <<= 2;
    r7 += r3;
    r5 = rd32(r7 + 4u);
    r7 = rd32(r7 + 8u);
    if ((s32)r5 <= (s32)r7) goto L6ce;
    r0 = r7 << 5;
    r5 <<= 2;
    r0 += r13;
    r3 = rd32(r0 + r5);
    r3 += 1u;
    wr32(r0 + r5, r3);
    goto L6e2;

L6ce:
    r0 = r5 << 5;
    r7 <<= 2;
    r0 += r13;
    r3 = rd32(r0 + r7);
    r3 += 1u;
    wr32(r0 + r7, r3);

L6e2:
    r7 = r4;
    r3 = r10;
    r7 <<= 2;
    r3 += 0x68u;
    r7 <<= 2;
    r7 += r3;
    r5 = rd32(r7 + 8u);
    r7 = rd32(r7 + 0xcu);
    if ((s32)r5 <= (s32)r7) goto L718;
    r0 = r7 << 5;
    r5 <<= 2;
    r0 += r13;
    r3 = rd32(r0 + r5);
    r3 += 1u;
    wr32(r0 + r5, r3);
    goto L72c;

L718:
    r0 = r5 << 5;
    r7 <<= 2;
    r0 += r13;
    r3 = rd32(r0 + r7);
    r3 += 1u;
    wr32(r0 + r7, r3);

L72c:
    r7 = r4;
    r3 = r10;
    r7 <<= 2;
    r3 += 0x68u;
    r7 <<= 2;
    r7 += r3;
    r5 = rd32(r7 + 0xcu);
    r7 = rd32(r7);
    if ((s32)r5 <= (s32)r7) goto L756;
    r0 = r7 << 5;
    r5 <<= 2;
    r0 += r13;
    r3 = rd32(r0 + r5);
    r3 += 1u;
    wr32(r0 + r5, r3);
    goto L76a;

L756:
    r0 = r5 << 5;
    r7 <<= 2;
    r0 += r13;
    r3 = rd32(r0 + r7);
    r3 += 1u;
    wr32(r0 + r7, r3);

L76a:
    r0 = 0x64u;
    r2 = rd32(r10 + r0);
    r4 += 1u;
    if (r4 >= r2) goto L778;
    goto L652;

L778:
    r2 = rd32(r10);
    r9 = r15;
    r3 = 0u;
    r8 = r6;
    r4 = r6;
    r9 += 0x40u;
    r5 = 0xffffffffu;
    if (r3 >= r2) goto L79a;

L78a:
    r0 = r4;
    r4 += 1u;
    r0 <<= 2;
    wr32(r0 + r9, r5);
    r3 = rd32(r10);
    if (r4 < r3) goto L78a;

L79a:
    r0 = 0x64u;
    r3 = rd32(r10 + r0);
    r2 = 0u;
    r5 = r6;
    if (r2 < r3) goto L7aa;
    goto L8f4;

L7aa:
    r2 = 0xc8u;
    r3 = r5;
    r3 <<= 2;
    r2 += r10;
    r3 += r2;
    r1 = rd32(r3);
    if (r1 != 0u) goto L7be;
    goto L8e6;

L7be:
    r4 = r5;
    r12 = r10;
    r4 <<= 2;
    r12 += 0x68u;
    r4 <<= 2;
    r12 += r4;
    r7 = rd32(r12);
    r12 = rd32(r12 + 4u);
    if ((s32)r7 <= (s32)r12) goto L7e2;
    r0 = r12 << 5;
    r0 += r13;
    r11 = r7;
    goto L7f0;

L7e2:
    r0 = r7 << 5;
    r11 = r12;
    r0 += r13;

L7f0:
    r11 <<= 2;
    r11 = rd32(r0 + r11);
    r12 = r10;
    if (r11 != 1u) goto L80e;
    r7 = r10;
    r7 += 0x68u;
    r7 += r4;
    r0 = rd32(r7);
    r8 += 1u;
    r3 = rd32(r7 + 4u);
    r0 <<= 2;
    wr32(r0 + r9, r3);

L80e:
    r12 += 0x68u;
    r12 += r4;
    r7 = rd32(r12 + 4u);
    r12 = rd32(r12 + 8u);
    if ((s32)r7 <= (s32)r12) goto L82c;
    r0 = r12 << 5;
    r0 += r13;
    r11 = r7;
    goto L83a;

L82c:
    r0 = r7 << 5;
    r11 = r12;
    r0 += r13;

L83a:
    r11 <<= 2;
    r11 = rd32(r0 + r11);
    r12 = r10;
    if (r11 != 1u) goto L858;
    r7 = r10;
    r7 += 0x68u;
    r7 += r4;
    r0 = rd32(r7 + 4u);
    r8 += 1u;
    r3 = rd32(r7 + 8u);
    r0 <<= 2;
    wr32(r0 + r9, r3);

L858:
    r12 += 0x68u;
    r12 += r4;
    r7 = rd32(r12 + 8u);
    r12 = rd32(r12 + 0xcu);
    if ((s32)r7 <= (s32)r12) goto L874;
    r0 = r12 << 5;
    r0 += r13;
    r11 = r7;
    goto L882;

L874:
    r0 = r7 << 5;
    r11 = r12;
    r0 += r13;

L882:
    r11 <<= 2;
    r11 = rd32(r0 + r11);
    r12 = r10;
    if (r11 != 1u) goto L8a0;
    r7 = r10;
    r7 += 0x68u;
    r7 += r4;
    r0 = rd32(r7 + 8u);
    r8 += 1u;
    r3 = rd32(r7 + 0xcu);
    r0 <<= 2;
    wr32(r0 + r9, r3);

L8a0:
    r12 += 0x68u;
    r12 += r4;
    r7 = rd32(r12 + 0xcu);
    r12 = rd32(r12);
    if ((s32)r7 <= (s32)r12) goto L8bc;
    r0 = r12 << 5;
    r0 += r13;
    r11 = r7;
    goto L8ca;

L8bc:
    r0 = r7 << 5;
    r11 = r12;
    r0 += r13;

L8ca:
    r11 <<= 2;
    r11 = rd32(r0 + r11);
    if (r11 != 1u) goto L8e6;
    r7 = r10;
    r7 += 0x68u;
    r7 += r4;
    r0 = rd32(r7 + 0xcu);
    r8 += 1u;
    r3 = rd32(r7);
    r0 <<= 2;
    wr32(r0 + r9, r3);

L8e6:
    r0 = 0x64u;
    r2 = rd32(r10 + r0);
    r5 += 1u;
    if (r5 >= r2) goto L8f4;
    goto L7aa;

L8f4:
    r0 = 0xe0u;
    wr32(r10 + r0, r8);
    if (r8 != 0u) goto L900;
    goto Laa6;

L900:
    r0 = rd32(r9);
    r11 = r6;
    if (r0 != 0xffffffffu) goto L916;

L908:
    r11 += 1u;
    r0 = r11 << 2;
    r0 = rd32(r0 + r9);
    if (r0 == 0xffffffffu) goto L908;

L916:
    wr32(r15, r6);
    goto La9c;

L91c:
    r4 = r11;
    r4 <<= 1;
    r3 = r11;
    r2 = r10;
    r4 += r3;
    r3 = r15;
    r2 += 4u;
    r7 = 0x8c0fd5bcu;
    r4 <<= 2;
    r13 = r15;
    r2 += r4;
    r6 = r7;
    r1 = rd32(r2);
    r3 += 0x34u;
    r0 = rd32(r2 + 4u);
    r6 += 0x24u;
    wr32(r3, r1);
    r13 += 0x1cu;
    wr32(r3 + 4u, r0);
    r5 = r13;
    r1 = rd32(r2 + 8u);
    r5 += 8u;
    wr32(r3 + 8u, r1);
    r3 = r10;
    r3 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    r4 += r3;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);
    fr5 = fr5 - fr4;
    fr8 = fr8 - fr7;
    fr9 = fr9 - fr6;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r13, fr8);
    r0 = r11;
    r0 <<= 2;
    r4 = r10;
    r11 = rd32(r0 + r9);
    r6 = r7;
    r4 += 4u;
    r7 = r15;
    r13 = r11;
    r3 = r11;
    r13 <<= 1;
    r13 += r3;
    r13 <<= 2;
    r4 += r13;
    r6 += 0x24u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    r7 += 0x10u;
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
    r6 = r10;
    r6 += 4u;
    fr5 = fr5 - fr4;
    r6 += r13;
    r4 = r15;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r4 += 0x34u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    r7 = r15;
    fr6 = rdf32(r6);
    r6 += 4u;
    r7 += 0x34u;
    fr9 = rdf32(r4);
    r4 += 4u;
    r5 = r7;
    fr4 = rdf32(r6);
    r0 = 0x8c038ac4u;
    fr5 = rdf32(r4);
    r4 = r15;
    fr9 = fr9 + fr6;
    r4 += 0x34u;
    fr5 = fr5 + fr4;
    r5 += 8u;
    fr8 = fr8 + fr7;
    r6 = r15;
    r6 += 0x34u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    r5 = r6;
    r5 += 8u;
    wrf32(r7, fr8);
    fr6 = rdf32(r4);
    r4 += 4u;
    fr4 = rdf32(r0);
    fr5 = rdf32(r4);
    r4 += 4u;
    fr7 = fr4;
    fr6 = fr6 * fr7;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r5, fr4);
    r4 = r15;
    r5 -= 4u;
    wrf32(r5, fr5);
    r5 = r15;
    r5 += 0x10u;
    wrf32(r6, fr6);
    fr7 = rdf32(r5);
    r5 += 4u;
    r4 += 0x1cu;
    fr10 = rdf32(r4);
    r4 += 4u;
    r7 = r15;
    fr6 = rdf32(r5);
    r5 += 4u;
    r7 += 0x28u;
    fr9 = rdf32(r4);
    r4 += 4u;
    r6 = r7;
    fr4 = rdf32(r5);
    r6 += 8u;
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r4 = 0xe4u;
    r5 = r15;
    r12 = 0x8c0612f4u;
    r5 += 0x28u;
    r4 += r10;
    r6 -= 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    r13 = rd32(r15);
    r3 = r13;
    r13 <<= 1;
    r13 += r3;
    r13 <<= 2;
    r4 += r13;

    /* jsr @r12 (0x8c0612f4), delay slot already applied: r4 = r10 + 228 + 12*count. */
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    args.fr[5] = fr9;
    args.fr[6] = fr10;
    args.fr[7] = 0.0f;
    fill_stack_args(&args, r15);
    (void)tc_call(r12, &args);

    r4 = 0xe4u;
    r0 = 0x8c038accu;
    fr4 = rdf32(r0);
    r6 = r15;
    r4 += r10;
    r7 = r15;
    r4 += r13;
    fr7 = fr4;
    fr5 = rdf32(r4);
    r4 += 4u;
    r6 += 4u;
    r5 = r6;
    r5 += 8u;
    fr6 = rdf32(r4);
    r4 += 4u;
    fr5 = fr5 * fr7;
    r7 += 4u;
    fr4 = rdf32(r4);
    r4 = r15;
    r4 += 4u;
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr6);
    r5 = r7;
    wrf32(r6, fr5);
    r6 = r15;
    fr9 = rdf32(r4);
    r4 += 4u;
    r6 += 0x34u;
    fr7 = rdf32(r6);
    r6 += 4u;
    r5 += 8u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr8 = fr8 + fr6;
    fr9 = fr9 + fr7;
    fr5 = fr5 + fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    r2 = rd32(r15);
    r2 += 1u;
    wr32(r15, r2);

La9c:
    r3 = rd32(r15);
    if (r3 >= r8) goto Laa6;
    goto L91c;

Laa6:
    return;
}
