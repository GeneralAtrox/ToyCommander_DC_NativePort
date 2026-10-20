#include "tc_rt.h"

void fn_8c09d888(u32 param_1, s32 param_2)
{
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = param_1;
    u32 r5 = 0;
    u32 r6 = (u32)param_2;
    u32 r7 = 0;
    u32 r8 = sh4_r(8);
    u32 r9 = sh4_r(9);
    u32 r10 = sh4_r(10);
    u32 r11 = sh4_r(11);
    u32 r12 = sh4_r(12);
    u32 r13 = sh4_r(13);
    u32 r14 = sh4_r(14);
    int t = 0;
    TcArgs args = {{0, 0, 0, 0},
                   {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                   {0, 0, 0, 0, 0, 0, 0, 0},
                   {0, 0, 0, 0}};

    /* block 0x8c09d888 */
    r7 = rd32(r4 + 4);
    r5 = rd8(r7 + 2);
    r0 = (u32)(s32)(s16)rd16(r7);
    r3 = rd32(r4 + 8);
    t = (int)(r0 & 1u);          /* shar r0: T = old bit 0 */
    r0 = 0;                      /* bf/s delay slot */
    if (t == 0) goto L89e;
    r2 = rd32(r7 + 4);
    r13 = r14 + r2;

L89e:
    r1 = r0 & 0xffu;
    r0 = (u32)(s32)(s16)rd16(r7 + 8);
    r7 = r7 + 8;
    r5 = r5 + r1;
    t = (int)(r0 & 1u);
    r0 = (u32)((s32)r0 >> 1);
    r2 = rd32(r3 + r0);          /* bt/s delay slot */
    if (t) goto L8b2;
    t = (r2 == r6);
    r0 = (u32)(s32)(s8)rd8(r7 + 2);  /* bt/s delay slot */
    if (t) goto L89e;

L8b2:
    wr32(r4 + 4, r7);
    wr32(r4 + 0x10, r2);
    r5 = (u32)((s32)r5 >> 1);

L8b8:
    r6 = (u32)(s32)(s8)rd8(r10);
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1;
    r6 = (u32)((s32)r6 >> 1);
    t = ((r0 & 1u) == 0u);
    r0 = (u32)(s32)(s8)(u8)r6;   /* exts.b delay slot */
    if (t) goto L8ce;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1;
    r3 = rd32(r4);
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r3;

L8ce:
    r6 = (u32)(s32)(s8)rd8(r10);
    r0 = r0 + 0xFFFFFF80u;
    r0 = r0 << 2;
    r6 = (u32)((s32)r6 >> 1);
    r3 = rd32(r8 + r0);
    r12 = r12 + r3;
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1;
    t = ((r0 & 1u) == 0u);
    r0 = (u32)(s32)(s8)(u8)r6;   /* exts.b delay slot */
    if (t) goto L8ec;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1;
    r10 = r10 << 2;
    r3 = rd32(r4);
    r10 = r10 << 1;
    r10 = r10 + r3;

L8ec:
    r0 = r0 + 0xFFFFFF80u;
    r6 = (u32)(s32)(s8)rd8(r10);
    r0 = r0 << 2;
    r3 = rd32(r8 + r0);
    r6 = (u32)((s32)r6 >> 1);
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1;
    r3 = r3 << 16;
    r12 = r12 + r3;
    t = ((r0 & 1u) == 0u);
    r0 = (u32)(s32)(s8)(u8)r6;   /* exts.b delay slot */
    if (t) goto L90c;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1;
    r10 = r10 << 2;
    r3 = rd32(r4);
    r10 = r10 << 1;
    r10 = r10 + r3;

L90c:
    r0 = r0 << 2;
    r6 = rd32(r13);
    r3 = rd32(r8 + r0);
    r2 = 0x00ffffffu;
    r11 = r11 + r3;
    r1 = 0xff000000u;
    r6 = r6 & r2;
    r3 = r6;
    r3 = r3 << 16;
    r3 = r3 & r1;
    r6 = r6 + r3;
    r3 = r12;
    r3 = r3 + r11;
    r6 = r6 + r3;
    wr32(r14, r6);
    r7 = (u32)(s32)(s8)rd8(r10);
    r7 = (u32)((s32)r7 >> 1);
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1;
    t = ((r0 & 1u) == 0u);
    r0 = (u32)(s32)(s8)(u8)r7;   /* exts.b delay slot */
    if (t) goto L940;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1;
    r3 = rd32(r4);
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r3;

L940:
    r0 = r0 << 2;
    r7 = rd32(r13 + 4);
    r3 = rd32(r8 + r0);
    r2 = 0x0000ff00u;
    r11 = r11 + r3;
    r1 = 0x00ff00ffu;
    r7 = r7 & r2;
    r3 = r7;
    r3 = r3 << 16;
    r7 = r7 + r3;
    r6 = r6 & r1;
    r7 = r7 + r6;
    r7 = r7 + r11;
    wr32(r14 + 4, r7);
    r7 = (u32)(s32)(s8)rd8(r10);
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1;
    r7 = (u32)((s32)r7 >> 1);
    t = ((r0 & 1u) == 0u);
    r0 = (u32)(s32)(s8)(u8)r7;   /* exts.b delay slot */
    if (t) goto L972;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1;
    r3 = rd32(r4);
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r3;

L972:
    r7 = rd32(r13 + 8);
    r0 = r0 << 2;
    r2 = 0x0000ff00u;
    r3 = rd32(r8 + r0);
    r11 = r11 + r3;
    r7 = r7 & r2;
    r3 = r7;
    r3 = r3 << 16;
    r7 = r7 + r3;
    r7 = r7 + r6;
    r7 = r7 + r11;
    wr32(r14 + 8, r7);
    r7 = (u32)(s32)(s8)rd8(r10);
    r7 = (u32)((s32)r7 >> 1);
    r0 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1;
    t = ((r0 & 1u) == 0u);
    r0 = (u32)(s32)(s8)(u8)r7;   /* exts.b delay slot */
    if (t) goto L9a0;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1;
    r3 = rd32(r4);
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r3;

L9a0:
    r0 = r0 << 2;
    r7 = rd32(r13 + 12);
    r5 = r5 - 1u;                /* dt r5 */
    t = (r5 == 0u);
    r2 = 0x0000ff00u;
    r13 = r13 + 16;
    r3 = rd32(r8 + r0);
    r7 = r7 & r2;
    r11 = r11 + r3;
    r3 = r7;
    r3 = r3 << 16;
    r7 = r7 + r3;
    r7 = r7 + r6;
    r7 = r7 + r11;
    wr32(r14 + 12, r7);
    r14 = r14 + 16;             /* bt/s delay slot */
    if (t) goto L9c4;
    goto L8b8;

L9c4:
    r6 = rd32(r4 + 0x10);
    /* jmp @r6: tail call with the registers as they are here */
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = rd32(0x8cffe000u + 0);
    args.s[1] = rd32(0x8cffe000u + 4);
    args.s[2] = rd32(0x8cffe000u + 8);
    args.s[3] = rd32(0x8cffe000u + 12);
    args.s[4] = rd32(0x8cffe000u + 16);
    args.s[5] = rd32(0x8cffe000u + 20);
    args.s[6] = rd32(0x8cffe000u + 24);
    args.s[7] = rd32(0x8cffe000u + 28);
    sh4_set_r(8, r8);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);
    (void)tc_call(r6, &args);
    return;
}
