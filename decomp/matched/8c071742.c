#include "tc_rt.h"

/* One call to an original function: r4..r7 as the original sets them.
 * r14 is runtime state kept live by the harness (tc_call applies the callee's own change to it),
 * so it is never written from a cached copy here. */
static u32 call_fn(u32 target, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    return tc_call(target, &a);
}

/* pref @r14; add #0x20,r14: the slot at r14 was never stored to by the original, so the store
 * queue still holds the block it sent 0x40 bytes earlier. Copy that block back, then advance r14. */
static void sq_pref_advance(void)
{
    u32 a = sh4_r(14);
    /* pref only has an effect inside the store-queue window (0xe0000000..0xe3ffffff);
     * for an ordinary RAM address it does nothing, so nothing is copied there. */
    if ((a & 0xfc000000u) == 0xe0000000u) {
        wr32(a + 0x00u, rd32(a - 0x40u + 0x00u));
        wr32(a + 0x04u, rd32(a - 0x40u + 0x04u));
        wr32(a + 0x08u, rd32(a - 0x40u + 0x08u));
        wr32(a + 0x0cu, rd32(a - 0x40u + 0x0cu));
        wr32(a + 0x10u, rd32(a - 0x40u + 0x10u));
        wr32(a + 0x14u, rd32(a - 0x40u + 0x14u));
        wr32(a + 0x18u, rd32(a - 0x40u + 0x18u));
        wr32(a + 0x1cu, rd32(a - 0x40u + 0x1cu));
    }
    sh4_set_r(14, a + 0x20u);
}

/* mov.l value,@(r14 - 0x20): r14 is read live, never cached */
static void store_r14_m20(u32 value)
{
    wr32(sh4_r(14) - 0x20u, value);
}

void fn_8c071742(u32 param_1, s32 param_2, s32 param_3)
{
    const u32 SP = 0x8cffe000u;      /* r15 at entry */
    const u32 F = SP - 0x78u;        /* r15 after the prologue: the frame */
    const u32 G1 = 0x8c0fc39cu;
    const u32 G2 = 0x8c0fc390u;
    const u32 G3 = 0x8c0fc3f0u;
    const u32 G4 = 0x8c0fc3f8u;
    const u32 FN_A = 0x8c055094u;
    const u32 FN_B = 0x8c0716b4u;
    const u32 FN_C = 0x8c075768u;
    const u32 LIT_F = 0xf0000000u;

    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u;
    u32 r4 = (u32)param_1, r5 = (u32)param_2, r6 = (u32)param_3, r7 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;
    u32 pr = 0u;

    /* prologue: push r13, r12, r11, r10, r9, r8, PR */
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    wr32(SP - 4u, r13);
    wr32(SP - 8u, r12);
    wr32(SP - 12u, r11);
    wr32(SP - 16u, r10);
    wr32(SP - 20u, r9);
    wr32(SP - 24u, r8);
    wr32(SP - 28u, pr);

    r1 = 0u;
    wr32(F + 0x18u, r4);
    r4 = r1;
    r2 = G1;
    wr32(F + 0x30u, r5);
    r4 = r4 >> 1;
    wr32(F + 0x28u, r6);
    r3 = rd32(r2) + 4u;
    wr32(F + 0x1cu, r3);
    wr32(F + 0x34u, r1);
    r1 = F + 0x38u;
    r3 = G2;
    wr32(F + 0x08u, r1);
    r1 = r1 + 0xcu;
    wr32(F + 0x10u, r1);
    r1 = r1 + 0xcu;
    wr32(F + 0x14u, r1);
    r1 = rd32(F + 0x18u);
    r5 = rd32(r3);
    r1 = (u32)rd16(r1);
    r1 = r1 << 4;
    r1 = r1 + r5;
    r2 = r1;
    wr32(F + 0x04u, r1);
    r6 = rd32(r2 + 0xcu);
    if ((s32)r6 < 0) {
        r4 = r4 | 4u;
    }
    wr32(F + 0x24u, r4);
    r2 = rd32(F + 0x18u) + 4u;
    wr32(F + 0x18u, r2);
    r3 = (u32)rd16(r2) << 4;
    r5 = r5 + r3;
    wr32(F + 0x00u, r5);
    r3 = r5;
    r5 = rd32(r3 + 0xcu);
    r4 = rd32(F + 0x24u);
    r4 = r4 >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    r3 = 1u;
    r5 = r4;
    wr32(F + 0x0cu, r5);
    wr32(F + 0x20u, r3);
    r2 = rd32(F + 0x30u) + 8u;
    wr32(F + 0x30u, r2);
    r3 = rd32(F + 0x28u) - 2u;
    goto L_b52;

L_7cc:
    r2 = rd32(F + 0x1cu) + 4u;
    wr32(F + 0x1cu, r2);
    r0 = rd32(F + 0x20u) ^ 1u;
    wr32(F + 0x20u, r0);
    r3 = rd32(F + 0x30u) + 8u;
    wr32(F + 0x30u, r3);
    r1 = rd32(F + 0x18u) + 4u;
    wr32(F + 0x18u, r1);
    r2 = rd32(F + 0x00u);
    r11 = rd32(F + 0x04u);
    wr32(F + 0x04u, r2);
    r3 = (u32)rd16(r1) << 4;
    r1 = G2;
    r2 = rd32(r1);
    r3 = r3 + r2;
    wr32(F + 0x00u, r3);
    r3 = rd32(F + 0x10u);
    r4 = rd32(F + 0x08u);
    wr32(F + 0x08u, r3);
    wr32(F + 0x10u, r4);
    r3 = (u32)(((s32)rd32(F + 0x34u)) >> 1);
    wr32(F + 0x34u, r3);
    r4 = rd32(F + 0x0cu);
    r3 = rd32(F + 0x00u);
    r5 = rd32(r3 + 0xcu);
    r4 = r4 >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    r5 = r4;
    wr32(F + 0x0cu, r5);
    r0 = r5;
    if (r0 == 7u) {
        goto L_b4e;
    }

    /* 8c071828 */
    r3 = rd32(F + 0x0cu);
    if (r3 == 0u) {
        goto L_84a;
    }
    r6 = rd32(F + 0x04u);
    r5 = r11;
    r7 = rd32(F + 0x00u);
    r3 = rd32(G4);
    r4 = rd32(F + 0x20u);
    r0 = call_fn(r3, r4, r5, r6, r7);
    if (r0 != 0u) {
        goto L_b4e;
    }
    goto L_85e;

L_84a:
    r6 = rd32(F + 0x04u);
    r5 = r11;
    r7 = rd32(F + 0x00u);
    r2 = rd32(G3);
    r4 = rd32(F + 0x20u);
    r0 = call_fn(r2, r4, r5, r6, r7);
    if (r0 != 0u) {
        goto L_b4e;
    }

L_85e:
    r0 = rd32(F + 0x34u);
    if ((r0 & 1u) != 0u) {
        goto L_870;
    }
    r3 = rd32(F + 0x1cu);
    r5 = rd32(F + 0x08u);
    r4 = rd32(r3 - 8u);
    call_fn(FN_A, r4, r5, r6, r7);

L_870:
    r3 = rd32(F + 0x34u);
    r4 = 2u;
    if ((r3 & 2u) != 0u) {
        goto L_882;
    }
    r3 = rd32(F + 0x1cu);
    r5 = rd32(F + 0x10u);
    r4 = rd32(r3 - 4u);
    call_fn(FN_A, r4, r5, r6, r7);

L_882:
    r4 = 3u;
    wr32(F + 0x34u, r4);
    r0 = rd32(F + 0x0cu) & r4;
    if (r0 == 0u) {
        goto L_8a2;
    }
    if (r0 == 1u) {
        goto L_996;
    }
    if (r0 == 2u) {
        goto L_9ac;
    }
    goto L_9be;

L_8a2:
    r5 = rd32(F + 0x08u);
    r4 = r11;
    call_fn(FN_C, r4, r5, r6, r7);
    r5 = rd32(F + 0x10u);
    r4 = rd32(F + 0x04u);
    call_fn(FN_C, r4, r5, r6, r7);
    r2 = rd32(F + 0x0cu);
    if (r2 == 0u) {
        goto L_8bc;
    }
    goto L_9be;

L_8bc:
    r4 = rd32(F + 0x1cu);
    r5 = rd32(F + 0x08u);
    r4 = rd32(r4);
    call_fn(FN_A, r4, r5, r6, r7);
    r5 = rd32(F + 0x08u);
    r4 = rd32(F + 0x00u);
    call_fn(FN_C, r4, r5, r6, r7);
    r2 = rd32(F + 0x28u) - 1u;
    wr32(F + 0x28u, r2);
    if (r2 != 0u) {
        goto L_8da;
    }
    goto L_ae2;

L_8da:
    r2 = rd32(F + 0x1cu) + 4u;
    wr32(F + 0x1cu, r2);
    r0 = rd32(F + 0x20u) ^ 1u;
    wr32(F + 0x20u, r0);
    r3 = rd32(F + 0x30u) + 8u;
    wr32(F + 0x30u, r3);
    r1 = rd32(F + 0x18u) + 4u;
    wr32(F + 0x18u, r1);
    r2 = rd32(F + 0x00u);
    r11 = rd32(F + 0x04u);
    wr32(F + 0x04u, r2);
    r3 = (u32)rd16(r1) << 4;
    r1 = G2;
    r2 = rd32(r1);
    r3 = r3 + r2;
    wr32(F + 0x00u, r3);
    r3 = rd32(F + 0x10u);
    r4 = rd32(F + 0x08u);
    wr32(F + 0x08u, r3);
    wr32(F + 0x10u, r4);
    r3 = rd32(F + 0x00u);
    r4 = rd32(F + 0x0cu);
    r5 = rd32(r3 + 0xcu);
    r4 = r4 >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    r5 = r4;
    r3 = r5;
    wr32(F + 0x0cu, r5);
    if (r3 != 0u) {
        goto L_978;
    }
    r6 = rd32(F + 0x04u);
    r5 = r11;
    r7 = rd32(F + 0x00u);
    r2 = rd32(G3);
    r4 = rd32(F + 0x20u);
    r0 = call_fn(r2, r4, r5, r6, r7);
    if (r0 == 0u) {
        goto L_8bc;
    }
    store_r14_m20(LIT_F);
    goto L_990;

L_978:
    r6 = rd32(F + 0x04u);
    r5 = r11;
    r7 = rd32(F + 0x00u);
    r3 = rd32(G4);
    r4 = rd32(F + 0x20u);
    r0 = call_fn(r3, r4, r5, r6, r7);
    if (r0 == 0u) {
        goto L_9be;
    }
    store_r14_m20(LIT_F);

L_990:
    goto L_b4e;

L_996:
    r5 = rd32(F + 0x08u);
    r6 = rd32(F + 0x04u);
    r7 = rd32(F + 0x10u);
    r4 = r11;
    call_fn(FN_B, r4, r5, r6, r7);
    r5 = rd32(F + 0x10u);
    r4 = rd32(F + 0x04u);
    call_fn(FN_C, r4, r5, r6, r7);
    goto L_9be;

L_9ac:
    r5 = rd32(F + 0x08u);
    r4 = r11;
    call_fn(FN_C, r4, r5, r6, r7);
    r5 = rd32(F + 0x10u);
    r6 = r11;
    r7 = rd32(F + 0x08u);
    r4 = rd32(F + 0x04u);
    call_fn(FN_B, r4, r5, r6, r7);
    goto L_9be;

L_9be:
    wr32(F + 0x24u, 1u);
    r5 = rd32(F + 0x14u);
    r4 = rd32(F + 0x1cu);
    r12 = rd32(F + 0x0cu);
    r4 = rd32(r4);
    call_fn(FN_A, r4, r5, r6, r7);
    r4 = rd32(F + 0x28u) - 1u;
    if (r4 == 0u) {
        goto L_a34;
    }

    /* 8c0719d2 */
    r4 = rd32(F + 0x18u) + 4u;
    r2 = G2;
    r4 = (u32)rd16(r4) << 4;
    r3 = rd32(r2);
    r4 = r4 + r3;
    wr32(F + 0x2cu, r4);
    r5 = rd32(F + 0x2cu);
    r4 = rd32(F + 0x0cu);
    r5 = rd32(r5 + 0xcu);
    r4 = r4 >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    r5 = r4;
    wr32(F + 0x0cu, r5);
    r0 = r5;
    if (r0 == 7u) {
        goto L_a34;
    }

    /* 8c071a02 */
    r0 = rd32(F + 0x20u) ^ 1u;
    r3 = rd32(F + 0x0cu);
    r4 = r0;
    if (r3 == 0u) {
        goto L_a22;
    }
    r6 = rd32(F + 0x00u);
    r7 = rd32(F + 0x2cu);
    r3 = rd32(G4);
    r5 = rd32(F + 0x04u);
    r0 = call_fn(r3, r4, r5, r6, r7);
    if (r0 != 0u) {
        goto L_a34;
    }
    wr32(F + 0x24u, 0u);
    goto L_a34;

L_a22:
    r6 = rd32(F + 0x00u);
    r7 = rd32(F + 0x2cu);
    r1 = rd32(G3);
    r5 = rd32(F + 0x04u);
    r0 = call_fn(r1, r4, r5, r6, r7);
    if (r0 != 0u) {
        goto L_a34;
    }
    wr32(F + 0x24u, 0u);

L_a34:
    r13 = rd32(F + 0x24u);
    r0 = r12;
    if (r0 == 2u) {
        goto L_a68;
    }
    if (r0 == 3u) {
        goto L_a86;
    }
    if (r0 == 4u) {
        goto L_aaa;
    }
    if (r0 == 5u) {
        goto L_abe;
    }
    if (r0 == 6u) {
        goto L_acc;
    }

    /* default: 8c071a4e */
    r5 = rd32(F + 0x08u);
    r6 = rd32(F + 0x00u);
    r7 = rd32(F + 0x14u);
    r4 = r11;
    call_fn(FN_B, r4, r5, r6, r7);
    r2 = rd32(F + 0x24u);
    if (r2 == 0u) {
        /* pref @r14; add #0x20,r14 */
        sq_pref_advance();
    }
    r5 = rd32(F + 0x14u);
    r4 = rd32(F + 0x00u);
    goto L_aa0;

L_a68:
    r5 = rd32(F + 0x14u);
    r4 = rd32(F + 0x00u);
    call_fn(FN_C, r4, r5, r6, r7);
    r5 = rd32(F + 0x10u);
    r6 = rd32(F + 0x00u);
    r7 = rd32(F + 0x14u);
    r4 = rd32(F + 0x04u);
    call_fn(FN_B, r4, r5, r6, r7);
    r2 = rd32(F + 0x24u);
    if (r2 == 0u) {
        /* pref @r14; add #0x20,r14 */
        sq_pref_advance();
    }
    goto L_ad8;

L_a86:
    r12 = rd32(F + 0x00u);
    r5 = rd32(F + 0x08u);
    r7 = rd32(F + 0x14u);
    r6 = r12;
    r4 = r11;
    call_fn(FN_B, r4, r5, r6, r7);
    r5 = rd32(F + 0x10u);
    r6 = r12;
    r7 = rd32(F + 0x14u);
    r4 = rd32(F + 0x04u);
    call_fn(FN_B, r4, r5, r6, r7);
    r5 = rd32(F + 0x14u);
    r4 = r12;
    goto L_aa0;

L_aa0:
    call_fn(FN_C, r4, r5, r6, r7);
    goto L_ad8;

L_aaa:
    r5 = rd32(F + 0x14u);
    r6 = r11;
    r7 = rd32(F + 0x08u);
    r4 = rd32(F + 0x00u);
    call_fn(FN_B, r4, r5, r6, r7);
    r2 = rd32(F + 0x24u);
    if (r2 == 0u) {
        /* pref @r14; add #0x20,r14 */
        sq_pref_advance();
    }

L_abe:
    r5 = rd32(F + 0x14u);
    r6 = rd32(F + 0x04u);
    r7 = rd32(F + 0x10u);
    r4 = rd32(F + 0x00u);
    call_fn(FN_B, r4, r5, r6, r7);
    goto L_ad8;

L_acc:
    r5 = rd32(F + 0x14u);
    r6 = r11;
    r7 = rd32(F + 0x08u);
    r4 = rd32(F + 0x00u);
    call_fn(FN_B, r4, r5, r6, r7);
    r13 = 1u;

L_ad8:
    r3 = rd32(F + 0x28u) - 1u;
    wr32(F + 0x28u, r3);
    if (r3 != 0u) {
        goto L_af0;
    }

L_ae2:
    store_r14_m20(LIT_F);
    goto L_b5e;

L_af0:
    r2 = rd32(F + 0x1cu);
    r2 = r2 + 4u;
    wr32(F + 0x1cu, r2);
    r0 = rd32(F + 0x20u) ^ 1u;
    wr32(F + 0x20u, r0);
    r3 = rd32(F + 0x30u) + 8u;
    wr32(F + 0x30u, r3);
    r1 = rd32(F + 0x18u) + 4u;
    wr32(F + 0x18u, r1);
    r2 = rd32(F + 0x00u);
    r11 = rd32(F + 0x04u);
    wr32(F + 0x04u, r2);
    r2 = rd32(F + 0x2cu);
    wr32(F + 0x00u, r2);
    r2 = rd32(F + 0x10u);
    r4 = rd32(F + 0x08u);
    wr32(F + 0x08u, r2);
    r2 = rd32(F + 0x14u);
    wr32(F + 0x10u, r2);
    wr32(F + 0x14u, r4);
    if (r13 == 0u) {
        goto L_b40;
    }
    store_r14_m20(LIT_F);
    r3 = rd32(F + 0x24u);
    if (r3 != 0u) {
        goto L_b4e;
    }
    r0 = rd32(F + 0x0cu);
    if (r0 == 7u) {
        goto L_b4e;
    }
    goto L_9be;

L_b40:
    r3 = rd32(F + 0x0cu);
    if (r3 != 0u) {
        goto L_9be;
    }
    goto L_8bc;

L_b4e:
    r3 = rd32(F + 0x28u) - 1u;

L_b52:
    wr32(F + 0x28u, r3);
    if ((s32)r3 > 0) {
        goto L_7cc;
    }

L_b5e:
    r1 = rd32(F + 0x1cu) + 4u;
    wr32(G1, r1);
    return;
}
