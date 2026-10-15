#include "tc_rt.h"

/* Load r4..r7 (the argument registers) of the next call. */
static void set_regs(TcArgs *a, u32 r4, u32 r5, u32 r6, u32 r7)
{
    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
}

void fn_8c05355a(u32 param_1, s32 param_2, u32 param_3)
{
    TcArgs a = {0};
    u32 sp = 0x8cffe000u - 36u; /* r15 after the prologue */
    u32 r0, r4, r5, r6, r7, r9, r10, r11, r12, r13, v, b;

    /* prologue: push r13..r8, then PR (PR is not visible to C, so it is written as 0) */
    wr32(sp + 32u, sh4_r(13));
    wr32(sp + 28u, sh4_r(12));
    wr32(sp + 24u, sh4_r(11));
    wr32(sp + 20u, sh4_r(10));
    wr32(sp + 16u, sh4_r(9));
    wr32(sp + 12u, sh4_r(8));
    wr32(sp + 8u, 0u);

    r11 = param_3 & 3u;
    r9 = param_3 & 4u;
    wr32(sp, (u32)param_2);

    set_regs(&a, (u32)param_2, (u32)param_2, param_3, 0u);
    r10 = tc_call(0x8c05327cu, &a);

    r6 = sp + 4u;
    wr32(r6, rd32(rd32(0x8c0fc398u)));
    r7 = 0x8c0a7758u;
    r5 = 0x8c0fc3b8u;
    r12 = 0x8c0fc3a0u;
    r4 = rd32(r5);

    if (r10 == 0u) {
        /* block A: iVar7 == 0 */
        r13 = (r4 == 0u) ? 0x8c0a7708u : 0x8c0a7718u;
        wr32(param_1, rd32(r7 + 12u * r11));
    } else {
        /* block B: iVar7 != 0 */
        if (r4 == 0u && (rd8(r12) & 4u) == 0u) {
            wr32(r5, rd32(r10 + 0x34u));
        }
        v = rd32(r5);
        r13 = (v == 1u) ? 0x8c0a7738u : ((v == 0u) ? 0x8c0a7728u : 0x8c0a7748u);

        r4 = (u32)rd16(r12) & 0xf000u;
        r0 = (r4 == 0u) ? 4u : (r4 >> 12);
        set_regs(&a, r4, r5, r6, r7);
        a.rlo[0] = r0;
        a.rlo[1] = 0x1404u;
        a.rlo[2] = r13 + 8u;
        a.rlo[3] = 0x8c067c2cu;
        tc_call(0x8c067c2cu, &a);

        r4 = r7 + 12u * r11;
        if (rd32(0x8c0fc3ecu) == 0x8c075036u) {
            wr32(param_1, rd32(r4 + 4u));
        } else {
            wr32(param_1, rd32(r4 + 8u));
        }

        r4 = 0x8c1127e4u;
        r0 = (u32)(s32)(s8)rd8(r12);
        if ((r0 & 2u) == 0u) {
            wr32(r4, 0x8c07523eu);
        } else {
            set_regs(&a, r4, r5, r6, r7);
            a.rlo[0] = r0;
            a.rlo[1] = 0x402u;
            a.rlo[2] = r12;
            a.rlo[3] = 0x8c081b58u;
            r0 = tc_call(0x8c081b58u, &a);
            wr32(r4, rd32(0x8c0a76f8u + (r0 << 2)));
        }

        r4 = r13;
        wr32(0x8c0fc3e4u, rd32(rd32(sp) + 0x10u));
        wr32(r4 + 0xcu, r10);

        r0 = ((rd8(r12) & 4u) != 0u) ? 1u : 0u;
        set_regs(&a, r4, r5, r6, r7);
        a.rlo[0] = r0;
        a.rlo[1] = 0xc01u;
        a.rlo[2] = r13 + 8u;
        a.rlo[3] = 0x8c067c2cu;
        r0 = tc_call(0x8c067c2cu, &a);

        set_regs(&a, r4, r5, r6, r7);
        a.rlo[0] = r0;
        a.rlo[1] = 0x704u;
        a.rlo[2] = r12;
        a.rlo[3] = 0x8c081b58u;
        r0 = tc_call(0x8c081b58u, &a);

        set_regs(&a, r4, r5, r6, r7);
        a.rlo[0] = r0;
        a.rlo[1] = 0xd04u;
        a.rlo[2] = r13 + 8u;
        a.rlo[3] = 0x8c067c2cu;
        tc_call(0x8c067c2cu, &a);
    }

    /* shared tail (LAB_8c0536b4) */
    r0 = (r11 == 3u) ? 0u : 1u;
    set_regs(&a, r4, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = 0x1a02u;
    a.rlo[2] = r13;
    a.rlo[3] = 0x8c067c2cu;
    tc_call(0x8c067c2cu, &a);

    r0 = ((rd8(r6) & 8u) != 0u) ? 1u : 0u;
    set_regs(&a, r4, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = 0xb01u;
    a.rlo[2] = r13 + 8u;
    a.rlo[3] = 0x8c067c2cu;
    tc_call(0x8c067c2cu, &a);

    v = rd32(r5);
    set_regs(&a, r4, r5, r6, r7);
    if (v == 1u) {
        tc_call(0x8c07554cu, &a);
    } else if (v == 0u) {
        tc_call(0x8c07552cu, &a);
    } else {
        tc_call(0x8c07553cu, &a);
        b = rd8(r12);
        if ((b & 0x10u) != 0u) {
            wr8(r13 + 0xbu, (u8)((rd8(r13 + 0xbu) & 0xe3u) | 4u));
            r9 = 1u;
        } else {
            wr8(r13 + 0xbu, (u8)((rd8(r13 + 0xbu) & 0xe3u) | 0x14u));
        }
    }

    /* LAB_8c053762 */
    r4 = 0x8c0fc3c4u;
    r0 = (u32)(s32)(s8)rd8(r12 + 1u);
    r5 = 0x8c0fc3f0u;
    r7 = 0x8c0fc3f8u;
    r6 = 0x8c0fc3f4u;
    r0 = ((r0 & 2u) != 0u) ? 1u : 0u;
    wr32(r4, r0);
    if (r0 == 0u) {
        wr32(r5, 0x8c070ac0u);
        wr32(r6, 0x8c0708d8u);
        wr32(r7, 0x8c070934u);
    } else {
        wr32(r5, 0x8c070a4eu);
        wr32(r6, 0x8c070a6eu);
        wr32(r7, 0x8c070a7eu);
    }

    /* LAB_8c05379a */
    if (r9 == 0u) {
        b = rd8(r13) | 0x80u;
    } else {
        b = rd8(r13) & 0x7fu;
    }
    wr8(r13, (u8)b);
    set_regs(&a, r13, r5, r6, r7);
    tc_call(0x8c07557cu, &a);
}
