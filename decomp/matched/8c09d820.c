#include "tc_rt.h"

void fn_8c09d820(u32 param_1, s32 param_2)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r13;
    u32 r14;
    u32 t;
    u32 i;
    TcArgs args;

    r4 = param_1;
    r6 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r13 = sh4_r(13);
    r14 = sh4_r(14);

    r7 = rd32(r4 + 4u);
    r5 = (u32)rd8(r7 + 2u);
    r0 = (u32)(s32)(s16)rd16(r7);
    r3 = rd32(r4 + 8u);
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    r0 = 0u;
    r2 = 0u;
    if (t != 0u) {
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }

L836:
    r1 = r0 & 0xffu;
    r0 = (u32)(s32)(s16)rd16(r7 + 8u);
    r7 = r7 + 8u;
    r5 = r5 + r1;
    t = r0 & 1u;
    r0 = (u32)(((s32)r0) >> 1);
    r2 = rd32(r3 + r0);
    if (t != 0u) {
        goto L84a;
    }
    /* loop test (fall-through from bt/s at 8c09d842) */
    t = (r2 == r6) ? 1u : 0u;
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    if (t != 0u) {
        goto L836;
    }

L84a:
    wr32(r4 + 4u, r7);
    wr32(r4 + 16u, r2);
    t = r5 & 1u;
    r5 = (u32)(((s32)r5) >> 1);

L850:
    r6 = (u32)(s32)(s8)rd8(r10);
    r6 = (u32)(((s32)r6) >> 1);
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    t = ((r0 & 1u) == 0u) ? 1u : 0u;
    r0 = (u32)(s32)(s8)(u8)(r6 & 0xffu);
    if (t != 0u) {
        goto L866;
    }
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r10 = r10 << 2;
    r3 = rd32(r4);
    r10 = r10 << 1;
    r10 = r10 + r3;

L866:
    r0 = r0 << 2;
    r6 = rd32(r13);
    r5 = r5 - 1u;
    t = (r5 == 0u) ? 1u : 0u;
    r3 = rd32(r8 + r0);
    r13 = r13 + 16u;
    r11 = r11 + r3;
    r6 = r6 + r11;
    wr32(r14, r6);
    wr32(r14 + 4u, r6);
    wr32(r14 + 8u, r6);
    wr32(r14 + 12u, r6);
    r14 = r14 + 16u;
    if (t == 0u) {
        goto L850;
    }

    /* tail jump: jmp @r6 with r12 = 0 in the delay slot */
    r6 = rd32(r4 + 16u);
    sh4_set_r(8, r8);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, 0u);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        args.rlo[i] = 0u;
    }
    (void)tc_call(r6, &args);
    return;
}
