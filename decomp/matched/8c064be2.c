#include "tc_rt.h"

/* Fills the arguments of a call the way the original has them at its jsr: r4..r7, the stack words
 * at sp (the callee's stack arguments), no float arguments (the callees take none) and no SHC r0..r3
 * (the caller sets rlo when the callee takes them). */
static void set_args(TcArgs *args, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    u32 i;

    args->r[0] = r4;
    args->r[1] = r5;
    args->r[2] = r6;
    args->r[3] = r7;
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4 * i);
    }
    for (i = 0; i < 4; i++) {
        args->rlo[i] = 0;
    }
}

void fn_8c064be2(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs a;
    u32 sp;
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r13;
    u32 fpul;
    f32 fr0, fr1, fr2, fr3;

    /* Entry sp is 0x8cffe000. The prologue pushes 7 words (0x1c bytes) and then reserves 0x10 bytes. */
    sp = 0x8cffe000u - 0x2cu;
    r11 = param_1;
    r8 = param_2;
    r9 = param_3;
    if (r11 == 0) {
        return;
    }

    r2 = rd32(r11 + 0x1c);
    if (r2 == 0) {
        return;
    }
    r3 = rd32(r11 + 0x1c);
    r2 = 0x20000000u;
    r1 = rd32(r3);
    if ((r1 & r2) == 0) {
        return;
    }

    r4 = rd32(r11 + 4);
    r0 = 0x8c0fd674u;
    r12 = rd32(r0);
    if (r4 == 0) {
        return;
    }

    r2 = rd32(r11 + 0x1c);
    r0 = 0x68u;
    r7 = 0x8c0a76c4u;
    fr3 = rdf32(r2 + r0);
    r2 = rd32(r4 + 0x20);
    fpul = (u32)sh4_ftrc(fr3);
    r1 = rd32(r7);
    r3 = fpul + r2;
    if (r1 >= r3) {
        goto L_7c;
    }
    r0 = rd32(r11);
    if (r0 == 1) {
        goto L_7c;
    }

    r3 = rd32(r8);
    r2 = rd32(r8 + 4);
    wr32(r4 + 8, r3);
    wr32(r4 + 0xc, r2);
    r3 = rd32(r8 + 8);
    wr32(r4 + 0x10, r3);
    r1 = rd32(r9);
    r0 = rd32(r9 + 4);
    wr32(r4 + 0x14, r1);
    wr32(r4 + 0x18, r0);
    r1 = rd32(r9 + 8);
    wr32(r4 + 0x1c, r1);
    return;

L_7c:
    r2 = 0x8c0a84b8u;
    r10 = 0x8c068220u;
    r5 = rd32(r2);
    r6 = 0;
    if ((s32)r5 <= 0) {
        return;
    }

L_loop:
    r2 = rd32(r12);
    if (r2 != 0) {
        goto L_next;
    }

    /* Free slot: call 0x8c081c2c(r0=0x5c, r1=r12, r2=r4). */
    r3 = 0x8c081c2cu;
    r2 = r4;
    r1 = r12;
    r0 = 0x5cu;
    set_args(&a, sp, r4, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    a.rlo[2] = r2;
    a.rlo[3] = r3;
    tc_call(r3, &a);

    r2 = r4;
    wr32(r11 + 4, r12);
    wr32(r12 + 4, r4);
    if (r12 != r2) {
        goto L_ac;
    }
    wr32(r12 + 4, r6);

L_ac:
    r2 = rd32(r7);
    fr2 = 0.0f;
    wr32(r12 + 0x20, r2);
    r3 = rd32(r11 + 0x1c);
    r3 = rd32(r3 + 0x10);
    r2 = r2 + r3;
    wr32(r12 + 0x24, r2);
    r2 = r12 + 0x40;
    r3 = rd32(r11 + 0x1c) + 0x40;
    r1 = rd32(r3);
    r0 = rd32(r3 + 4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    r0 = 0x4cu;
    r1 = rd32(r3 + 8);
    wr32(r2 + 8, r1);
    r2 = rd32(r11 + 0x1c);
    fr3 = rdf32(r2 + r0);
    if (fr2 == fr3) {
        goto L_d5a;
    }

    /* Non-zero float at +0x4c: first set of updates on the record at r12+0x40. */
    r1 = rd32(r11 + 0x1c);
    r13 = r12 + 0x40;
    fr1 = 1.0f;
    fr3 = rdf32(r1 + r0);
    wrf32(sp + 4, fr3);
    fr3 = rdf32(0x8c064e40u);
    fr2 = rdf32(sp + 4);
    fr2 = fr2 * fr3;
    fr1 = fr1 - fr2;
    wrf32(sp + 0xc, fr1);
    set_args(&a, sp, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    fpul = r0;
    fr2 = rdf32(sp + 4);
    fr0 = rdf32(0x8c064e44u);
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(sp + 0xc);
    fr3 = fr0 * fr2 + fr3;
    fr2 = rdf32(r13);
    fr2 = fr2 * fr3;
    wrf32(r13, fr2);
    sp -= 4;
    wr32(sp, r13 + 4);
    set_args(&a, sp, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    fpul = r0;
    fr2 = rdf32(sp + 8);
    fr0 = rdf32(0x8c064e44u);
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(sp + 0x10);
    r3 = rd32(sp);
    sp += 4;
    fr3 = fr0 * fr2 + fr3;
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);
    sp -= 4;
    wr32(sp, r13 + 8);
    set_args(&a, sp, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    fpul = r0;
    fr2 = rdf32(sp + 8);
    fr0 = rdf32(0x8c064e44u);
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(sp + 0x10);
    r3 = rd32(sp);
    sp += 4;
    fr3 = fr0 * fr2 + fr3;
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);

L_d5a:
    r3 = rd32(r11 + 0x1c);
    r2 = r12 + 0x4c;
    fr2 = 0.0f;
    r3 = r3 + 0x50;
    r1 = rd32(r3);
    r0 = rd32(r3 + 4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    r0 = 0x5cu;
    r1 = rd32(r3 + 8);
    wr32(r2 + 8, r1);
    r2 = rd32(r11 + 0x1c);
    fr3 = rdf32(r2 + r0);
    if (fr2 == fr3) {
        goto L_df6;
    }

    /* Non-zero float at +0x5c: second set of updates on the record at r12+0x4c. */
    r1 = rd32(r11 + 0x1c);
    r13 = r12 + 0x4c;
    fr1 = 1.0f;
    fr3 = rdf32(r1 + r0);
    wrf32(sp, fr3);
    fr3 = rdf32(0x8c064e40u);
    fr2 = rdf32(sp);
    fr2 = fr2 * fr3;
    fr1 = fr1 - fr2;
    wrf32(sp + 8, fr1);
    set_args(&a, sp, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    fpul = r0;
    fr2 = rdf32(sp);
    fr0 = rdf32(0x8c064e44u);
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(sp + 8);
    fr3 = fr0 * fr2 + fr3;
    fr2 = rdf32(r13);
    fr2 = fr2 * fr3;
    wrf32(r13, fr2);
    sp -= 4;
    wr32(sp, r13 + 4);
    set_args(&a, sp, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    fpul = r0;
    fr2 = rdf32(sp + 4);
    fr0 = rdf32(0x8c064e44u);
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(sp + 0xc);
    r3 = rd32(sp);
    sp += 4;
    fr3 = fr0 * fr2 + fr3;
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);
    sp -= 4;
    wr32(sp, r13 + 8);
    set_args(&a, sp, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    fpul = r0;
    fr2 = rdf32(sp + 4);
    fr0 = rdf32(0x8c064e44u);
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(sp + 0xc);
    r3 = rd32(sp);
    sp += 4;
    fr3 = fr0 * fr2 + fr3;
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);

L_df6:
    r3 = rd32(r8);
    r2 = rd32(r8 + 4);
    wr32(r12 + 8, r3);
    wr32(r12 + 0xc, r2);
    r3 = rd32(r8 + 8);
    wr32(r12 + 0x10, r3);
    r1 = rd32(r9);
    r0 = rd32(r9 + 4);
    wr32(r12 + 0x14, r1);
    wr32(r12 + 0x18, r0);
    r1 = rd32(r9 + 8);
    wr32(r12 + 0x1c, r1);
    r3 = rd32(r11);
    r3 = r3 + 1;
    wr32(r11, r3);
    return;

L_next:
    r5 = r5 - 1;
    r12 = r12 + 0x5c;
    if ((s32)r5 > 0) {
        goto L_loop;
    }
    return;
}
