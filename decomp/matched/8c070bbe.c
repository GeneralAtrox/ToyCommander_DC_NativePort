#include "tc_rt.h"

/* Call a callee with r4..r7 set. r14 is the live runtime state (kept by the harness; never set here). */
static u32 call_gen(u32 target, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs a = { { a4, a5, a6, a7 }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &a);
}

/* mov r14,r4; add #-0x20,r4; mov.l r3(=0xf0000000),@r4 */
static void store_f0_at_r14m20(void)
{
    u32 a = sh4_r(14) - 0x20u;
    wr32(a, 0xf0000000u);
}

/* pref @r14; add #0x20,r14 on a slot nothing wrote: the store queue still holds the block sent
 * 0x40 bytes earlier, so copy it to the slot first, then advance r14. */
static void sq_skip_slot(void)
{
    u32 a = sh4_r(14);
    u32 i;
    /* pref only acts on the store-queue window (0xe0000000..0xe3ffffff); a RAM slot is left alone */
    if (a >= 0xe0000000u && a < 0xe4000000u) {
        for (i = 0; i < 0x20u; i += 4u) {
            wr32(a + i, rd32((a - 0x40u) + i));
        }
    }
    sh4_set_r(14, a + 0x20u);
}

void fn_8c070bbe(u32 param_1, s32 param_2, s32 param_3)
{
    const u32 sp = 0x8cffdf8cu; /* r15 after the prologue (entry 0x8cffe000, 7 pushes, add #-0x58) */
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    u32 r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;

    /* prologue: mov.l r13..r8,@-r15 ; sts.l PR,@-r15 */
    r13 = sh4_r(13);
    r12 = sh4_r(12);
    r11 = sh4_r(11);
    r10 = sh4_r(10);
    r9 = sh4_r(9);
    r8 = sh4_r(8);
    wr32(0x8cffdffcu, r13);
    wr32(0x8cffdff8u, r12);
    wr32(0x8cffdff4u, r11);
    wr32(0x8cffdff0u, r10);
    wr32(0x8cffdfecu, r9);
    wr32(0x8cffdfe8u, r8);
    wr32(0x8cffdfe4u, 0u); /* PR value: not readable here */

    r4 = param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r3 = 0;
    wr32(sp + 0x04u, r4);
    r4 = r3;
    wr32(sp + 0x2cu, r5);
    wr32(sp + 0x24u, r6);
    r4 >>= 1;
    wr32(sp + 0x30u, r3);
    r3 = sp + 0x34u;
    r2 = r3 + 0x0cu;
    wr32(sp + 0x0cu, r3);
    wr32(sp + 0x14u, r2);
    r2 += 0x0cu;
    wr32(sp + 0x18u, r2);
    r2 = rd32(sp + 0x04u);
    r3 = 0x8c0fc390u;
    r1 = rd16(r2);
    r5 = rd32(r3);
    r1 <<= 4;
    r1 += r5;
    r2 = r1;
    wr32(sp + 0x08u, r1);
    r6 = rd32(r2 + 0x0cu);
    if ((s32)r6 < 0) {
        r1 = 4;
        r4 |= r1;
    }
    wr32(sp + 0x20u, r4);
    r2 = rd32(sp + 0x04u);
    r2 += 4u;
    wr32(sp + 0x04u, r2);
    r3 = rd16(r2);
    r3 <<= 4;
    r5 += r3;
    wr32(sp + 0x00u, r5);
    r3 = r5;
    r5 = rd32(r3 + 0x0cu);
    r4 = rd32(sp + 0x20u);
    r4 >>= 1;
    if ((s32)r5 < 0) {
        r2 = 4;
        r4 |= r2;
    }
    r3 = 1;
    r5 = r4;
    wr32(sp + 0x10u, r5);
    wr32(sp + 0x1cu, r3);
    r2 = rd32(sp + 0x2cu);
    r2 += 8u;
    wr32(sp + 0x2cu, r2);
    r3 = rd32(sp + 0x24u);
    r3 -= 2u;
    goto L_107c;

L_c42:
    r0 = rd32(sp + 0x1cu);
    r0 ^= 1u;
    wr32(sp + 0x1cu, r0);
    r3 = rd32(sp + 0x2cu);
    r3 += 8u;
    wr32(sp + 0x2cu, r3);
    r2 = rd32(sp + 0x04u);
    r2 += 4u;
    wr32(sp + 0x04u, r2);
    r1 = rd32(sp + 0x00u);
    r11 = rd32(sp + 0x08u);
    wr32(sp + 0x08u, r1);
    r3 = rd16(r2);
    r1 = 0x8c0fc390u;
    r2 = rd32(r1);
    r3 <<= 4;
    r3 += r2;
    wr32(sp + 0x00u, r3);
    r3 = rd32(sp + 0x14u);
    r4 = rd32(sp + 0x0cu);
    wr32(sp + 0x0cu, r3);
    wr32(sp + 0x14u, r4);
    r3 = rd32(sp + 0x30u);
    r3 = (u32)(((s32)r3) >> 1);
    wr32(sp + 0x30u, r3);
    r3 = rd32(sp + 0x00u);
    r4 = rd32(sp + 0x10u);
    r5 = rd32(r3 + 0x0cu);
    r4 >>= 1;
    if ((s32)r5 < 0) {
        r2 = 4;
        r4 |= r2;
    }
    r5 = r4;
    wr32(sp + 0x10u, r5);
    r0 = r5;
    if (r0 == 7u) goto L_1078;

    /* 8c070c98 */
    r3 = rd32(sp + 0x10u);
    r13 = rd32(sp + 0x04u);
    r12 = rd32(sp + 0x04u);
    r13 -= 4u;
    r12 -= 8u;
    if (r3 == 0) goto L_cc8;
    r7 = rd32(sp + 0x04u);
    r2 = 0x8c0fc3f4u;
    r6 = rd16(r13);
    r5 = rd16(r12);
    r7 = rd16(r7);
    r3 = rd32(r2);
    r4 = rd32(sp + 0x1cu);
    r0 = call_gen(r3, r4, r5, r6, r7);
    if (r0 != 0) goto L_1078;
    goto L_cde;

L_cc8:
    r3 = 0x8c0fc3f0u;
    r5 = r11;
    r6 = rd32(sp + 0x08u);
    r7 = rd32(sp + 0x00u);
    r2 = rd32(r3);
    r4 = rd32(sp + 0x1cu);
    r0 = call_gen(r2, r4, r5, r6, r7);
    if (r0 == 0) goto L_cde;
    goto L_1078;

L_cde:
    r0 = rd32(sp + 0x30u);
    r10 = 0x8c0fc394u;
    r8 = 0x8c0fc38cu;
    r9 = 0x8c0fc3e8u;
    if ((r0 & 1u) == 0) {
        /* 8c070cea */
        r0 = rd16(r12 + 2u);
        r5 = rd16(r12);
        r1 = rd32(r8);
        r3 = r0;
        r0 <<= 1;
        r6 = rd32(r10);
        r0 += r3;
        r3 = r5;
        r5 <<= 1;
        r2 = rd32(r9);
        r5 += r3;
        r5 <<= 2;
        r0 <<= 2;
        r5 += r1;
        r6 += r0;
        r4 = rd32(sp + 0x0cu);
        r0 = call_gen(r2, r4, r5, r6, r7);
    }

    /* 8c070d10 */
    r3 = rd32(sp + 0x30u);
    r4 = 2u;
    if ((r3 & r4) == 0) {
        /* 8c070d18 */
        r0 = rd16(r13 + 2u);
        r5 = rd16(r13);
        r2 = rd32(r8);
        r3 = r0;
        r0 <<= 1;
        r6 = rd32(r10);
        r0 += r3;
        r3 = r5;
        r5 <<= 1;
        r1 = rd32(r9);
        r5 += r3;
        r5 <<= 2;
        r0 <<= 2;
        r5 += r2;
        r6 += r0;
        r4 = rd32(sp + 0x14u);
        r0 = call_gen(r1, r4, r5, r6, r7);
    }

    /* 8c070d3e */
    r4 = 3u;
    wr32(sp + 0x30u, r4);
    r0 = rd32(sp + 0x10u);
    r0 &= r4;
    if (r0 == 0) goto L_d90;
    if (r0 == 1) goto L_e80;
    if (r0 == 2) goto L_e96;
    goto L_ea8;

L_d90:
    r3 = 0x8c075768u;
    r5 = rd32(sp + 0x0cu);
    r4 = r11;
    r0 = call_gen(0x8c075768u, r4, r5, r6, r7);
    r3 = 0x8c075768u;
    r5 = rd32(sp + 0x14u);
    r4 = rd32(sp + 0x08u);
    r0 = call_gen(0x8c075768u, r4, r5, r6, r7);
    r2 = rd32(sp + 0x10u);
    if (r2 == 0) goto L_daa;
    goto L_ea8;

L_daa:
    r6 = rd32(sp + 0x04u);
    r5 = rd32(sp + 0x04u);
    r0 = rd16(r6 + 2u);
    r5 = rd16(r5);
    r1 = rd32(r8);
    r3 = r0;
    r0 <<= 1;
    r6 = rd32(r10);
    r0 += r3;
    r3 = r5;
    r5 <<= 1;
    r2 = rd32(r9);
    r5 += r3;
    r5 <<= 2;
    r0 <<= 2;
    r5 += r1;
    r6 += r0;
    r4 = rd32(sp + 0x0cu);
    r0 = call_gen(r2, r4, r5, r6, r7);
    r3 = 0x8c075768u;
    r5 = rd32(sp + 0x0cu);
    r4 = rd32(sp + 0x00u);
    r0 = call_gen(0x8c075768u, r4, r5, r6, r7);
    r2 = rd32(sp + 0x24u);
    r2 -= 1u;
    wr32(sp + 0x24u, r2);
    if (r2 == 0) goto L_1012;

    /* 8c070dea */
    r0 = rd32(sp + 0x1cu);
    r0 ^= 1u;
    wr32(sp + 0x1cu, r0);
    r3 = rd32(sp + 0x2cu);
    r3 += 8u;
    wr32(sp + 0x2cu, r3);
    r2 = rd32(sp + 0x04u);
    r2 += 4u;
    wr32(sp + 0x04u, r2);
    r1 = rd32(sp + 0x00u);
    r11 = rd32(sp + 0x08u);
    wr32(sp + 0x08u, r1);
    r3 = rd16(r2);
    r1 = 0x8c0fc390u;
    r2 = rd32(r1);
    r3 <<= 4;
    r3 += r2;
    wr32(sp + 0x00u, r3);
    r3 = rd32(sp + 0x14u);
    r4 = rd32(sp + 0x0cu);
    wr32(sp + 0x0cu, r3);
    wr32(sp + 0x14u, r4);
    r3 = rd32(sp + 0x00u);
    r4 = rd32(sp + 0x10u);
    r5 = rd32(r3 + 0x0cu);
    r4 >>= 1;
    if ((s32)r5 < 0) {
        r2 = 4;
        r4 |= r2;
    }
    r5 = r4;
    r3 = r5;
    wr32(sp + 0x10u, r5);
    if (r3 != 0) goto L_e50;

    /* 8c070e34 */
    r3 = 0x8c0fc3f0u;
    r5 = r11;
    r6 = rd32(sp + 0x08u);
    r7 = rd32(sp + 0x00u);
    r2 = rd32(r3);
    r4 = rd32(sp + 0x1cu);
    r0 = call_gen(r2, r4, r5, r6, r7);
    if (r0 == 0) goto L_daa;
    store_f0_at_r14m20();
    goto L_1078;

L_e50:
    r13 = rd32(sp + 0x04u);
    r2 = 0x8c0fc3f4u;
    r6 = r13;
    r5 = r13;
    r6 -= 4u;
    r7 = rd16(r13);
    r5 -= 8u;
    r6 = rd16(r6);
    r5 = rd16(r5);
    r3 = rd32(r2);
    r4 = rd32(sp + 0x1cu);
    r0 = call_gen(r3, r4, r5, r6, r7);
    if (r0 == 0) goto L_ea8;
    store_f0_at_r14m20();
    goto L_1078;

L_e80:
    r5 = rd32(sp + 0x0cu);
    r6 = rd32(sp + 0x08u);
    r7 = rd32(sp + 0x14u);
    r4 = r11;
    r0 = call_gen(0x8c070b30u, r4, r5, r6, r7);
    r3 = 0x8c075768u;
    r5 = rd32(sp + 0x14u);
    r4 = rd32(sp + 0x08u);
    r0 = call_gen(0x8c075768u, r4, r5, r6, r7);
    goto L_ea8;

L_e96:
    r3 = 0x8c075768u;
    r5 = rd32(sp + 0x0cu);
    r4 = r11;
    r0 = call_gen(0x8c075768u, r4, r5, r6, r7);
    r5 = rd32(sp + 0x14u);
    r6 = r11;
    r7 = rd32(sp + 0x0cu);
    r4 = rd32(sp + 0x08u);
    r0 = call_gen(0x8c070b30u, r4, r5, r6, r7);

L_ea8:
    r2 = 1u;
    wr32(sp + 0x20u, r2);
    r6 = rd32(sp + 0x04u);
    r5 = rd32(sp + 0x04u);
    r0 = rd16(r6 + 2u);
    r5 = rd16(r5);
    r6 = rd32(r10);
    r2 = r0;
    r0 <<= 1;
    r1 = rd32(r8);
    r0 += r2;
    r2 = r5;
    r5 <<= 1;
    r3 = rd32(r9);
    r5 += r2;
    r12 = rd32(sp + 0x10u);
    r5 <<= 2;
    r0 <<= 2;
    r5 += r1;
    r6 += r0;
    r4 = rd32(sp + 0x18u);
    r0 = call_gen(r3, r4, r5, r6, r7);
    r4 = rd32(sp + 0x24u);
    r4 -= 1u;
    if (r4 == 0) goto L_f4e;

    /* 8c070ede */
    r7 = rd32(sp + 0x04u);
    r1 = 0x8c0fc390u;
    r7 += 4u;
    r7 = rd16(r7);
    r2 = rd32(r1);
    r3 = r7;
    r3 <<= 4;
    r3 += r2;
    r5 = r3;
    wr32(sp + 0x28u, r3);
    r5 = rd32(r5 + 0x0cu);
    r4 = rd32(sp + 0x10u);
    r4 >>= 1;
    if ((s32)r5 < 0) {
        r3 = 4;
        r4 |= r3;
    }
    r5 = r4;
    wr32(sp + 0x10u, r5);
    r0 = r5;
    if (r0 == 7u) goto L_f4e;

    /* 8c070f10 */
    r0 = rd32(sp + 0x1cu);
    r3 = rd32(sp + 0x10u);
    r0 ^= 1u;
    r4 = r0;
    if (r3 == 0) goto L_f3a;
    r6 = rd32(sp + 0x04u);
    r5 = rd32(sp + 0x04u);
    r2 = 0x8c0fc3f4u;
    r5 -= 4u;
    r6 = rd16(r6);
    r5 = rd16(r5);
    r3 = rd32(r2);
    r0 = call_gen(r3, r4, r5, r6, r7);
    if (r0 == 0) {
        r2 = 0;
        wr32(sp + 0x20u, r2);
    }
    goto L_f4e;

L_f3a:
    r3 = 0x8c0fc3f0u;
    r6 = rd32(sp + 0x00u);
    r7 = rd32(sp + 0x28u);
    r1 = rd32(r3);
    r5 = rd32(sp + 0x08u);
    r0 = call_gen(r1, r4, r5, r6, r7);
    if (r0 == 0) {
        r2 = 0;
        wr32(sp + 0x20u, r2);
    }

L_f4e:
    r13 = rd32(sp + 0x20u);
    r0 = r12;
    if (r0 == 2u) goto L_f82;
    if (r0 == 3u) goto L_fa0;
    if (r0 == 4u) goto L_fc4;
    if (r0 == 5u) goto L_fd8;
    if (r0 == 6u) goto L_ffc;

    /* default arm (8c070f68) */
    r5 = rd32(sp + 0x0cu);
    r6 = rd32(sp + 0x00u);
    r7 = rd32(sp + 0x18u);
    r4 = r11;
    r0 = call_gen(0x8c070b30u, r4, r5, r6, r7);
    r2 = rd32(sp + 0x20u);
    if (r2 == 0) sq_skip_slot();
    r5 = rd32(sp + 0x18u);
    r4 = rd32(sp + 0x00u);
    goto L_fba;

L_f82:
    r3 = 0x8c075768u;
    r5 = rd32(sp + 0x18u);
    r4 = rd32(sp + 0x00u);
    r0 = call_gen(0x8c075768u, r4, r5, r6, r7);
    r5 = rd32(sp + 0x14u);
    r6 = rd32(sp + 0x00u);
    r7 = rd32(sp + 0x18u);
    r4 = rd32(sp + 0x08u);
    r0 = call_gen(0x8c070b30u, r4, r5, r6, r7);
    r2 = rd32(sp + 0x20u);
    if (r2 == 0) sq_skip_slot();
    goto L_1008;

L_fa0:
    r12 = rd32(sp + 0x00u);
    r5 = rd32(sp + 0x0cu);
    r7 = rd32(sp + 0x18u);
    r6 = r12;
    r4 = r11;
    r0 = call_gen(0x8c070b30u, r4, r5, r6, r7);
    r5 = rd32(sp + 0x14u);
    r6 = r12;
    r7 = rd32(sp + 0x18u);
    r4 = rd32(sp + 0x08u);
    r0 = call_gen(0x8c070b30u, r4, r5, r6, r7);
    r5 = rd32(sp + 0x18u);
    r4 = r12;

L_fba:
    r0 = call_gen(0x8c075768u, r4, r5, r6, r7);
    goto L_1008;

L_fc4:
    r5 = rd32(sp + 0x18u);
    r6 = r11;
    r7 = rd32(sp + 0x0cu);
    r4 = rd32(sp + 0x00u);
    r0 = call_gen(0x8c070b30u, r4, r5, r6, r7);
    r2 = rd32(sp + 0x20u);
    if (r2 == 0) sq_skip_slot();

L_fd8:
    r5 = rd32(sp + 0x18u);
    r6 = rd32(sp + 0x08u);
    r7 = rd32(sp + 0x14u);
    r4 = rd32(sp + 0x00u);
    r0 = call_gen(0x8c070b30u, r4, r5, r6, r7);
    goto L_1008;

L_ffc:
    r5 = rd32(sp + 0x18u);
    r6 = r11;
    r7 = rd32(sp + 0x0cu);
    r4 = rd32(sp + 0x00u);
    r0 = call_gen(0x8c070b30u, r4, r5, r6, r7);
    r13 = 1u;

L_1008:
    r3 = rd32(sp + 0x24u);
    r3 -= 1u;
    wr32(sp + 0x24u, r3);
    if (r3 != 0) goto L_1020;

L_1012:
    /* 8c071012 */
    store_f0_at_r14m20();
    goto L_1088;

L_1020:
    r0 = rd32(sp + 0x1cu);
    r0 ^= 1u;
    wr32(sp + 0x1cu, r0);
    r3 = rd32(sp + 0x2cu);
    r3 += 8u;
    wr32(sp + 0x2cu, r3);
    r2 = rd32(sp + 0x04u);
    r2 += 4u;
    wr32(sp + 0x04u, r2);
    r1 = rd32(sp + 0x00u);
    r11 = rd32(sp + 0x08u);
    wr32(sp + 0x08u, r1);
    r1 = rd32(sp + 0x28u);
    wr32(sp + 0x00u, r1);
    r1 = rd32(sp + 0x14u);
    r4 = rd32(sp + 0x0cu);
    wr32(sp + 0x0cu, r1);
    r1 = rd32(sp + 0x18u);
    wr32(sp + 0x14u, r1);
    wr32(sp + 0x18u, r4);
    if (r13 == 0) goto L_106a;

    /* 8c07104c */
    store_f0_at_r14m20();
    r3 = rd32(sp + 0x20u);
    if (r3 != 0) goto L_1078;
    r0 = rd32(sp + 0x10u);
    if (r0 == 7u) goto L_1078;
    goto L_ea8;

L_106a:
    r3 = rd32(sp + 0x10u);
    if (r3 != 0) goto L_ea8;
    goto L_daa;

L_1078:
    r3 = rd32(sp + 0x24u);
    r3 -= 1u;

L_107c:
    r2 = r3;
    wr32(sp + 0x24u, r3);
    if ((s32)r2 <= 0) goto L_1088;
    goto L_c42;

L_1088:
    /* epilogue: r8..r13 and PR are restored from the stack slots written above; only r14 is live */
    return;
}
