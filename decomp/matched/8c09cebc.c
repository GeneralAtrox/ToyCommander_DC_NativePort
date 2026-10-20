#include "tc_rt.h"

/* pref @a into the store-queue window on a slot not stored to: the queue still holds
 * the block sent 0x40 bytes earlier, so copy it. */
static void sq_pref(u32 a)
{
    u32 s;
    u32 i;
    if (!(a >= 0xe0000000u && a <= 0xe3ffffffu)) {
        return;
    }
    s = a & ~0x1fu;
    for (i = 0; i < 32u; i += 4u) {
        wr32(s + i, rd32(s - 0x40u + i));
    }
}

/* Tail jump (jmp @r6) to another function. The original does not touch the stack,
 * so the callee's stack words are the guest words at r15 (0x8cffe000). */
static void tail_jump(u32 target, u32 a4, u32 a5, u32 a7,
                      u32 r11v, u32 r12v, u32 r13v, u32 r14v)
{
    TcArgs args;
    u32 i;

    sh4_set_r(11, r11v);
    sh4_set_r(12, r12v);
    sh4_set_r(13, r13v);
    sh4_set_r(14, r14v);

    args.r[0] = a4;
    args.r[1] = a5;
    args.r[2] = target;
    args.r[3] = a7;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0; i < 4; i++) {
        args.rlo[i] = 0;
    }
    (void)tc_call(target, &args);
}

void fn_8c09cebc(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r6 = (u32)param_2;
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r5 = 0;
    u32 r7 = 0;
    u32 r11 = 0;
    u32 r12 = 0;
    u32 r13 = sh4_r(13);
    u32 r14 = sh4_r(14);
    u32 t = 0;
    u32 fr1 = 0;
    u32 fr3 = 0;
    u32 stored = 0;

    r7 = rd32(r4 + 4u);
    r5 = rd8(r7 + 2u);
    r0 = (u32)(s32)(s16)rd16(r7);
    r3 = rd32(r4 + 8u);
    t = r0 & 1u;
    r0 = (u32)((s32)r0 >> 1);
    if (t != 0u) {
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }
    r0 = 0;

ced2:
    r1 = r0 & 0xffu;
    r0 = (u32)(s32)(s16)rd16(r7 + 8u);
    r7 += 8u;
    r5 += r1;
    t = r0 & 1u;
    r0 = (u32)((s32)r0 >> 1);
    r2 = rd32(r3 + r0);
    if (t != 0u) {
        goto cee6;
    }
    /* cee0 */
    t = (r2 == r6) ? 1u : 0u;
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    if (t != 0u) {
        goto ced2;
    }

cee6:
    wr32(r4 + 4u, r7);
    wr32(r4 + 0x10u, r2);
    t = r5 & 1u;
    r5 = (u32)((s32)r5 >> 1);
    sq_pref(r14);
    r1 = 0;
    if (t == 0u) {
        goto ce9c;
    }
    /* cef2 */
    fr1 = rd32(r13);
    r13 += 4u;
    wr32(r14, fr1);
    stored = r14;
    r14 += 8u;
    if ((s32)r5 > 0) {
        goto ce9c;
    }
    /* cefc */
    r6 = rd32(r4 + 0x10u);
    r12 = r1;
    r11 = r1;
    tail_jump(r6, r4, r5, r7, r11, r12, r13, r14);
    return;

ce9c:
    if (stored == 0u || ((r14 & ~0x1fu) != (stored & ~0x1fu))) {
        sq_pref(r14);
    }
    r14 -= 8u;
cea0:
    fr1 = rd32(r13);
    r13 += 4u;
    r14 += 8u;
    fr3 = rd32(r13);
    r13 += 4u;
    r1 = 0;
    r5 -= 1u;
    t = (r5 == 0u) ? 1u : 0u;
    wr32(r14, fr1);
    r14 += 8u;
    wr32(r14, fr3);
    if (t == 0u) {
        goto cea0;
    }
    /* ceb2 */
    r6 = rd32(r4 + 0x10u);
    r12 = r1;
    r14 += 8u;
    r11 = r1;
    tail_jump(r6, r4, r5, r7, r11, r12, r13, r14);
    return;
}
