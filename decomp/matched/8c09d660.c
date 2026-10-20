#include "tc_rt.h"

void fn_8c09d660(u32 param_1, s32 param_2)
{
    u32 r0, r1, r2, r3;
    u32 r4, r5, r6, r7;
    u32 r8, r9, r10, r11, r12, r13, r14;
    u32 target;
    u32 i;
    int t;
    TcArgs args;

    r4 = param_1;
    r6 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);

    r7 = rd32(r4 + 4u);
    r5 = (u32)rd8(r7 + 2u);
    r0 = (u32)(s32)(s16)rd16(r7);
    r3 = rd32(r4 + 8u);
    if ((r0 & 1u) != 0u) {
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }
    r0 = 0u;

L676:
    r1 = r0 & 0xffu;
    r0 = (u32)(s32)(s16)rd16(r7 + 8u);
    r7 = r7 + 8u;
    r5 = r5 + r1;
    t = ((r0 & 1u) != 0u);
    r0 = (u32)((s32)r0 >> 1);
    r2 = rd32(r3 + r0);
    if (t) goto L68a;
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    if (r2 == r6) goto L676;

L68a:
    wr32(r4 + 4u, r7);
    wr32(r4 + 0x10u, r2);
    r7 = 0x00ffffffu;
    r5 = (u32)((s32)r5 >> 1);

L692:
    r6 = (u32)(s32)(s8)rd8(r10);
    r6 = (u32)((s32)r6 >> 1);
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    t = ((r0 & 1u) == 0u);
    r0 = (u32)(s32)(s8)(u8)(r6 & 0xffu);
    if (t) goto L6a8;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r10 = r10 << 3;
    r3 = rd32(r4);
    r10 = r10 + r3;

L6a8:
    r0 = r0 - 0x80u;
    r6 = (u32)(s32)(s8)rd8(r10);
    r0 = r0 << 2;
    r3 = rd32(r8 + r0);
    r6 = (u32)((s32)r6 >> 1);
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    r12 = r12 + r3;
    t = ((r0 & 1u) == 0u);
    r0 = (u32)(s32)(s8)(u8)(r6 & 0xffu);
    if (t) goto L6c6;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = (r10 << 3) + r3;

L6c6:
    r6 = (u32)(s32)(s8)rd8(r10);
    r0 = r0 - 0x80u;
    r0 = r0 << 2;
    r6 = (u32)((s32)r6 >> 1);
    r3 = rd32(r8 + r0);
    r3 = r3 << 16;
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    r12 = r12 + r3;
    t = ((r0 & 1u) == 0u);
    r0 = (u32)(s32)(s8)(u8)(r6 & 0xffu);
    if (t) goto L6e6;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = (r10 << 3) + r3;

L6e6:
    r6 = rd32(r13);
    r5 = r5 - 1u;
    t = (r5 == 0u);
    r0 = r0 << 2;
    r6 = r6 & r7;
    r3 = rd32(r8 + r0);
    r2 = r6;
    r11 = r11 + r3;
    r2 = r2 << 16;
    r3 = 0xff000000u;
    r2 = r2 & r3;
    r6 = r6 + r2;
    r2 = r12;
    r2 = r2 + r11;
    r6 = r6 + r2;
    wr32(r14, r6);
    wr32(r14 + 4u, r6);
    wr32(r14 + 8u, r6);
    wr32(r14 + 12u, r6);
    r14 = r14 + 0x10u;
    r13 = r13 + 0x10u;
    if (!t) goto L692;

    /* 0x8c09d710: jmp @r6 (tail call to rd32(r4+0x10)) */
    r6 = rd32(r4 + 0x10u);
    target = r6;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
    }
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        args.rlo[i] = 0u;
    }

    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    (void)tc_call(target, &args);
    return;
}
