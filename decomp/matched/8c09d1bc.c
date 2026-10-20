#include "tc_rt.h"

void fn_8c09d1bc(u32 param_1, s32 param_2)
{
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = param_1;
    u32 r5 = 0u;
    u32 r6 = (u32)param_2;
    u32 r7 = 0u;
    u32 r8 = sh4_r(8);
    u32 r9 = sh4_r(9);
    u32 r10 = sh4_r(10);
    u32 r11 = sh4_r(11);
    u32 r12 = sh4_r(12);
    u32 r13 = sh4_r(13);
    u32 r14 = sh4_r(14);
    u32 t = 0u;
    u32 sq_last = 0xffffffffu;
    TcArgs args = {{0u, 0u, 0u, 0u},
                   {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                   {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                   {0u, 0u, 0u, 0u}};

    /* 0x8c09d1bc */
    r7 = rd32(r4 + 4u);
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    r5 = r0 & 0xffu;
    r0 = (u32)(s32)(s16)rd16(r7);
    r3 = rd32(r4 + 8u);
    t = r0 & 1u;
    r0 = (u32)((s32)r0 >> 1);
    r0 = 0u;
    if (t == 0u) goto L1d2;
    r2 = rd32(r7 + 4u);
    r13 = r14 + r2;

L1d2:
    /* 0x8c09d1d2 */
    r1 = r0 & 0xffu;
    r0 = (u32)(s32)(s16)rd16(r7 + 8u);
    r7 = r7 + 8u;
    r5 = r5 + r1;
    t = r0 & 1u;
    r0 = (u32)((s32)r0 >> 1);
    r2 = rd32(r3 + r0);
    if (t != 0u) goto L1e6;
    t = (r2 == r6) ? 1u : 0u;
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    if (t != 0u) goto L1d2;

L1e6:
    /* 0x8c09d1e6 */
    wr32(r4 + 4u, r7);
    wr32(r4 + 16u, r2);
    r0 = r8;

L1ee:
    /* 0x8c09d1ee */
    r8 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    if ((r14 & 0xfc000000u) == 0xe0000000u) {
        /* pref @r14 into the store-queue window: when this 32-byte block
         * has not been stored to yet in this call (first pref of the block),
         * the queue sends its stale buffer, which still holds the block sent
         * 0x40 bytes earlier: copy that block over it. */
        u32 blk = r14 & 0xffffffe0u;
        u32 k;
        if (blk != sq_last) {
            for (k = 0u; k < 32u; k += 4u) {
                wr32(blk + k, rd32(blk - 0x40u + k));
            }
            sq_last = blk;
        }
    }
    t = r8 & 1u;
    r8 = (u32)((s32)r8 >> 1);
    r2 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    r8 = r8 + 0xFFFFFF80u;
    r8 = r8 << 2;
    if (t != 0u) goto L19c;

L1fe:
    /* 0x8c09d1fe */
    t = r2 & 1u;
    r2 = (u32)((s32)r2 >> 1);
    r3 = rd32(r8 + r0);
    r2 = r2 + 0xFFFFFF80u;
    r12 = r12 + r3;
    if (t != 0u) goto L1ac;
    /* 0x8c09d208 */
    r2 = r2 << 2;
    r8 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;

L20e:
    /* 0x8c09d20e */
    r3 = rd32(r2 + r0);
    t = r8 & 1u;
    r8 = (u32)((s32)r8 >> 1);
    r6 = rd32(r13);
    r13 = r13 + 4u;
    r3 = r3 << 16;
    r1 = 0xff000000u;
    r12 = r12 + r3;
    r8 = r8 << 2;
    if (t == 0u) goto L228;
    /* 0x8c09d21e */
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r3;

L228:
    /* 0x8c09d228 */
    r2 = ~r1;
    r3 = rd32(r8 + r0);
    r6 = r6 & r2;
    r8 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    r11 = r11 + r3;
    r2 = r6;
    r2 = r2 << 16;
    r2 = r2 & r1;
    r3 = r12;
    r6 = r6 + r2;
    r3 = r3 + r11;
    t = r8 & 1u;
    r8 = (u32)((s32)r8 >> 1);
    r6 = r6 + r3;
    r7 = rd32(r13);
    r13 = r13 + 4u;
    wr32(r14, r6);
    if (t == 0u) goto L252;
    /* 0x8c09d248 */
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r2 = rd32(r4);
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r2;

L252:
    /* 0x8c09d252 */
    r2 = 0x0000ff00u;
    r8 = r8 << 2;
    r5 = r5 - 1u;
    t = (r5 == 0u) ? 1u : 0u;
    r3 = rd32(r8 + r0);
    r7 = r7 & r2;
    r11 = r11 + r3;
    r1 = r7;
    r3 = 0x00ff00ffu;
    r1 = r1 << 16;
    r6 = r6 & r3;
    r7 = r7 + r1;
    r6 = r6 + r7;
    r6 = r6 + r11;
    wr32(r14 + 4u, r6);
    r14 = r14 + 8u;
    if (t == 0u) goto L1ee;
    /* 0x8c09d272 */
    r6 = rd32(r4 + 16u);
    r8 = r0;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    sh4_set_r(8, r8);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);
    (void)tc_call(r6, &args);
    return;

L19c:
    /* 0x8c09d19c */
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r10 = r10 << 2;
    r3 = rd32(r4);
    r10 = r10 << 1;
    r10 = r10 + r3;
    r2 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    goto L1fe;

L1ac:
    /* 0x8c09d1ac */
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = r10 << 2;
    r10 = r10 << 1;
    r2 = r2 << 2;
    r10 = r10 + r3;
    r8 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    goto L20e;
}
