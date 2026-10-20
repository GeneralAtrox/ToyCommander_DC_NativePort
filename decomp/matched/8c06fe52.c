#include "tc_rt.h"

/* Call 0x8c06fd38 with r4..r7 = a0..a3. r14 is live runtime state: read it now, at the call. */
static void call_fd38(u32 a0, u32 a1, u32 a2, u32 a3, u32 sp)
{
    TcArgs t;
    u32 i;
    t.r[0] = a0;
    t.r[1] = a1;
    t.r[2] = a2;
    t.r[3] = a3;
    for (i = 0u; i < 8u; i++) {
        t.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 8u; i++) {
        t.fr[i] = 0.0f;
    }
    for (i = 0u; i < 4u; i++) {
        t.rlo[i] = 0u;
    }
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c06fd38u, &t);
}

/* Call 0x8c07579c with r4 = a0, r5 = a1. r14 is live runtime state: read it now, at the call. */
static void call_ga(u32 a0, u32 a1, u32 sp)
{
    TcArgs t;
    u32 i;
    t.r[0] = a0;
    t.r[1] = a1;
    t.r[2] = 0u;
    t.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        t.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 8u; i++) {
        t.fr[i] = 0.0f;
    }
    for (i = 0u; i < 4u; i++) {
        t.rlo[i] = 0u;
    }
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c07579cu, &t);
}

/* The original's `pref @r14; add #0x20,r14`: the pref sends the 32-byte store-queue slot at a. The
 * original never stored to that slot, so the queue still holds the block sent 0x40 bytes earlier:
 * copy those 32 bytes from a - 0x40 to a, then advance the live r14 by 0x20. */
static void sq_pref_advance(void)
{
    u32 a = sh4_r(14);
    u32 src = a - 0x40u;
    u32 i;
    /* pref only sends when the slot is in the store-queue window; elsewhere it does nothing. */
    if (a >= 0xe0000000u && a < 0xe4000000u) {
        for (i = 0u; i < 32u; i += 4u) {
            wr32(a + i, rd32(src + i));
        }
    }
    sh4_set_r(14, a + 0x20u);
}

u32 fn_8c06fe52(s32 param_1, u32 param_2)
{
    u32 sp = 0x8cffdfe0u; /* r15 after the prologue: 0x8cffe000 - 32 */
    u32 vA, vB, vC, vD, m;

    /* prologue: saves of r13, r12, r11, r10, r9, r8 (entry values), PR, then param_2 at @r15 */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));
    wr32(sp, param_2);

    /* global loads: r12 = [0x8c110cf4], r9 = [0x8c110cec], r13 = [0x8c110d30], r8 = [0x8c110d28] */
    vA = rd32(0x8c110cf4u);
    vB = rd32(0x8c110cecu);
    vC = rd32(0x8c110d30u);
    vD = rd32(0x8c110d28u);

    if (param_1 == 2) {
        /* 8c06fea2 */
        call_ga(vC, vA, sp);
        {
            u32 t4 = rd32(0x8c110d2cu);
            u32 t5 = rd32(0x8c110cf0u);
            u32 t6 = rd32(0x8c110d30u);
            u32 t7 = rd32(0x8c110cf4u);
            call_fd38(t4, t5, t6, t7, sp);
        }
        m = rd32(sp);
        if (m == 0u) {
            sq_pref_advance();
        }
        return rd32(sp);
    }
    if (param_1 == 3) {
        /* 8c06fec4 */
        call_fd38(vD, vB, vC, vA, sp);
        {
            u32 t4 = rd32(0x8c110d2cu);
            u32 t5 = rd32(0x8c110cf0u);
            u32 t6 = rd32(0x8c110d30u);
            u32 t7 = rd32(0x8c110cf4u);
            call_fd38(t4, t5, t6, t7, sp);
        }
        {
            u32 c4 = rd32(0x8c110d30u);
            u32 c5 = rd32(0x8c110cf4u);
            call_ga(c4, c5, sp);
        }
        return rd32(sp);
    }
    if (param_1 == 4) {
        /* 8c06fee8 */
        call_fd38(vC, vA, vD, vB, sp);
        m = rd32(sp);
        if (m == 0u) {
            sq_pref_advance();
        }
        {
            u32 t4 = rd32(0x8c110d30u);
            u32 t5 = rd32(0x8c110cf4u);
            u32 t6 = rd32(0x8c110d2cu);
            u32 t7 = rd32(0x8c110cf0u);
            call_fd38(t4, t5, t6, t7, sp);
        }
        return rd32(sp);
    }
    if (param_1 == 5) {
        /* 8c06ff0e */
        {
            u32 t6 = rd32(0x8c110d2cu);
            u32 t7 = rd32(0x8c110cf0u);
            call_fd38(vC, vA, t6, t7, sp);
        }
        return rd32(sp);
    }
    if (param_1 == 6) {
        /* 8c06ff20 */
        call_fd38(vC, vA, vD, vB, sp);
        return 1u;
    }

    /* default, 8c06fe8c */
    call_fd38(vD, vB, vC, vA, sp);
    m = rd32(sp);
    if (m == 0u) {
        sq_pref_advance();
    }
    {
        u32 c4 = rd32(0x8c110d30u);
        u32 c5 = rd32(0x8c110cf4u);
        call_ga(c4, c5, sp);
    }
    return rd32(sp);
}
