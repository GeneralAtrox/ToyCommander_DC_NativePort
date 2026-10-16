#include "tc_rt.h"

/* Calls a guest function with r4..r7 set, and the words at the frame base as its stack arguments. */
static u32 call_guest(u32 target, u32 f, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs a;
    u32 i;

    for (i = 0; i < 4; i++) {
        a.r[i] = 0;
        a.rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0;
    }
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(f + 4u * i);
    }
    return tc_call(target, &a);
}

/* jsr to 0x8c058382 (argument registers r4, r5 and r14). */
static void call_58382(u32 f, u32 a4, u32 a5)
{
    sh4_set_r(14, sh4_r(14));
    (void)call_guest(0x8c058382u, f, a4, a5, 0u, 0u);
}

void fn_8c072ae8(u32 param_1, s32 param_2, u32 param_r5)
{
    const u32 F = 0x8cffdfd0u; /* r15 after the prologue (0x8cffe000 - 0x30) */
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r9;
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r6;
    u32 r7;
    u32 Pb;
    u32 G;
    u32 newv;
    u32 res;
    u32 tgt;

    /* prologue: saves of r13..r8 (PR is not modelled) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));
    (void)param_r5;

    r11 = param_1;
    wr32(F + 4u, rd32(0x8c0fc39cu) + 4u);
    wr32(F + 16u, 0u);
    r12 = (u32)rd16(r11) << 4;
    r11 += 4u;
    r3 = (u32)rd16(r11) << 4;
    G = rd32(0x8c0fc390u);
    r12 = G + r12;
    wr32(F + 8u, G + r3);
    wr32(F + 12u, 1u);
    r9 = (u32)param_2 - 2u;

    for (;;) {
        /* LAB_8c072bf2 */
        if ((s32)r9 <= 0) {
            goto BF6;
        }
        /* LAB_8c072b30 */
        r11 += 4u;
        wr32(F + 4u, rd32(F + 4u) + 4u);
        r13 = r12;
        r0 = rd32(F + 12u) ^ 1u;
        wr32(F + 12u, r0);
        r3 = (u32)rd16(r11) << 4;
        G = rd32(0x8c0fc390u);
        r12 = rd32(F + 8u);
        r6 = r12;
        newv = G + r3;
        wr32(F + 8u, newv);
        wr32(F + 16u, (u32)((s32)rd32(F + 16u) >> 1));
        r7 = rd32(F + 8u);
        tgt = rd32(0x8c0fc3f0u);
        res = call_guest(tgt, F, r0, r13, r6, r7);
        if (res != 0) {
            goto BF0;
        }
        /* LAB_8c072b6a */
        if (rd32(F + 16u) == 0u) {
            /* LAB_8c072b70 */
            r3 = rd32(F + 4u);
            wr32(F + 0u, rd32(r3 - 8u));
        }
        /* LAB_8c072b78 */
        call_58382(F, r13, rd32(F + 0u));
        r2 = rd32(F + 4u);
        r3 = rd32(r2 - 4u);
        wr32(F + 0u, r3);
        call_58382(F, r12, r3);
        wr32(F + 16u, 2u);

        /* LAB_8c072b94 */
        for (;;) {
            r3 = rd32(F + 4u);
            r2 = rd32(r3);
            wr32(F + 0u, r2);
            call_58382(F, rd32(F + 8u), r2);
            r9 = r9 - 1u;
            if (r9 == 0u) {
                /* LAB_8c072ba6 */
                wr32(sh4_r(14) - 0x20u, 0xf0000000u);
                goto BF6;
            }
            /* LAB_8c072bb4 */
            r11 += 4u;
            Pb = r12;
            wr32(F + 4u, rd32(F + 4u) + 4u);
            r0 = rd32(F + 12u) ^ 1u;
            wr32(F + 12u, r0);
            r3 = (u32)rd16(r11) << 4;
            G = rd32(0x8c0fc390u);
            r12 = rd32(F + 8u);
            r6 = r12;
            newv = G + r3;
            r7 = newv;
            wr32(F + 8u, newv);
            tgt = rd32(0x8c0fc3f0u);
            res = call_guest(tgt, F, r0, Pb, r6, r7);
            if (res != 0) {
                break;
            }
        }
        /* LAB_8c072be6 */
        wr32(sh4_r(14) - 0x20u, 0xf0000000u);

BF0:
        /* LAB_8c072bf0 */
        r9 = r9 - 1u;
    }

BF6:
    /* LAB_8c072bf6 */
    wr32(0x8c0fc39cu, rd32(F + 4u) + 4u);
}
