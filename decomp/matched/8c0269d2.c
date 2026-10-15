#include "tc_rt.h"

/* Calls with the argument registers the original sets before its jsr/bsr. */
static u32 call_r4_r5(u32 target, u32 r4v, u32 r5v)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    args.r[0] = r4v;
    args.r[1] = r5v;
    return tc_call(target, &args);
}

static u32 call_r4_r5_r6(u32 target, u32 r4v, u32 r5v, u32 r6v)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    args.r[0] = r4v;
    args.r[1] = r5v;
    args.r[2] = r6v;
    return tc_call(target, &args);
}

static u32 call_034ae0(u32 target, u32 r4v, u32 r5v, f32 fr6, f32 fr7, f32 fr8)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    args.r[0] = r4v;
    args.r[1] = r5v;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    return tc_call(target, &args);
}

s32 fn_8c0269d2(f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = 0u;
    u32 r5 = 0u;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 r15 = 0u;

    /* prologue: mov.l r13..r8,@-r15 ; sts.l PR,@-r15 ; add #-0x20,r15 */
    r15 = 0x8cffe000u;
    r15 -= 4u;
    wr32(r15, sh4_r(13));
    r15 -= 4u;
    wr32(r15, sh4_r(12));
    r15 -= 4u;
    wr32(r15, sh4_r(11));
    r15 -= 4u;
    wr32(r15, sh4_r(10));
    r15 -= 4u;
    wr32(r15, sh4_r(9));
    r15 -= 4u;
    wr32(r15, sh4_r(8));
    r15 -= 4u;
    wr32(r15, 0u); /* PR: the caller's return address is not visible here */
    r15 -= 0x20u;

    r10 = 0x8c0c78a0u;
    r4 = 0u;
    r0 = 0xa4u;
    r3 = 0x8c0a72ecu;
    r2 = 0x8c0a72f0u;
    r8 = 0x8c0a72bcu;
    wr32(r3, r4);
    r3 = 1u;
    wr32(r2, r4);
    r5 = rd32(r10);
    r1 = r5;
    r0 = rd32(r0 + r1);
    r1 = 0x1c8u;
    r0 <<= 2;
    r1 += r5;
    r5 = rd32(r1);
    r5 += r0;
    wr32(r8, r3); /* delay slot of bra */
    goto LAB_8c026bac;

LAB_8c026a08:
    r13 = 0x3c0u;
    r11 = r5;
    (void)call_r4_r5(0x8c04eed8u, r11, r13);
    r1 = 0x1c8u;
    r3 = rd32(r8);
    r0 = rd32(r10);
    r3 -= 1u;
    r0 = rd32(r0 + r1);
    r3 <<= 2;
    wr32(r0 + r3, r11);
    r0 = 0xa4u;
    r3 = rd32(r8);
    wr32(r15, r3);
    r4 = rd32(r10);
    r12 = rd32(r10);
    r4 = rd32(r0 + r4);
    r0 += 4u;
    r12 = rd32(r0 + r12);
    r0 = r3;
    r0 -= 1u;
    r0 <<= 2;
    r9 = rd32(r0 + r12);
    r13 += r11;
    r0 = 0x100u;
    r12 = 0xffffffffu;
    r3 = r9;
    r3 += 0x1cu;
    wr32(r15 + 8u, r3);
    wr32(r0 + r11, r9);
    r0 = 0x6cu;
    r3 = rd32(r9 + 0xcu);
    wr32(r15 + 0x14u, r3);
    wr32(r15, r13);
    r3 = rd32(r15 + 0x14u);
    wr32(r0 + r11, r12);
    r0 += 0x18u;
    r3 <<= 2;
    r3 <<= 2;
    r13 += r3;
    r3 = rd32(r8);
    wr32(r0 + r11, r3);
    r0 = 0x108u;
    wr32(r0 + r11, r13);
    r3 = rd32(r9);
    if ((s32)r3 <= 0) goto LAB_8c026a78;
    r5 = rd32(r9);
    r4 = call_r4_r5(0x8c026954u, r13, r5);
    r13 += r4;

LAB_8c026a78:
    r0 = 0x10cu;
    wr32(r0 + r11, r13);
    r0 += 4u;
    r3 = rd32(r9 + 4u);
    r3 += r13;
    wr32(r0 + r11, r3);
    r0 -= 0xcu;
    wr32(r0 + r11, r12);
    r3 = rd32(r15);
    wr32(r15 + 0x1cu, r3);
    r2 = rd32(r15 + 8u);
    wr32(r15 + 0x18u, r2);
    r3 = rd32(r15 + 0x14u);
    goto LAB_8c026b0a;

LAB_8c026abc:
    r1 = rd32(r15 + 8u);
    r0 = 0x170u;
    r1 += 4u;
    wr32(r15 + 8u, r1);
    r1 -= 4u;
    r3 = rd32(r1);
    wr32(r15 + 4u, r3);
    r5 = rd32(r0 + r4);
    r0 = 0x174u;
    r3 = rd32(r0 + r4);
    wr32(r15 + 0xcu, r3);
    r12 = rd32(r15 + 4u);
    r12 -= 1u;
    r12 <<= 2;
    r0 = r3;
    r12 = rd32(r0 + r12);
    r3 = rd32(r12 + 0x14u);
    r5 = r12 + r3;
    (void)call_r4_r5_r6(0x8c04efa8u, r13, r5, rd32(r12 + 0x18u));
    r3 = rd32(r15);
    wr32(r3 + 8u, r13);
    r3 = rd32(r15);
    wr32(r3, r12);
    r2 = rd32(r12);
    r3 = rd32(r15);
    wr32(r3 + 4u, r2);
    r3 = rd32(r15);
    r3 += 0x10u;
    wr32(r15, r3);
    r3 = rd32(r15 + 0x10u);
    r4 = rd32(r12 + 0x18u);
    r3 -= 1u;
    r13 += r4;

LAB_8c026b0a:
    wr32(r15 + 0x10u, r3);
    r4 = rd32(r10);
    if ((s32)r3 > 0) goto LAB_8c026abc;
    r1 = rd32(r15 + 0x1cu);
    wr32(r15 + 0xcu, r1);
    r3 = rd32(r15 + 0x18u);
    wr32(r15 + 0x10u, r3);
    r2 = rd32(r15 + 0x14u);
    goto LAB_8c026b82;

LAB_8c026b1e:
    r1 = rd32(r15 + 0x10u);
    r0 = 0x170u;
    r1 += 4u;
    wr32(r15 + 0x10u, r1);
    r1 -= 4u;
    r3 = rd32(r1);
    wr32(r15, r3);
    r5 = rd32(r10);
    r4 = rd32(r0 + r5);
    r0 = 0x174u;
    r3 = rd32(r0 + r5);
    wr32(r15 + 4u, r3);
    r12 = rd32(r15);
    r12 -= 1u;
    r12 <<= 2;
    r0 = r3;
    r12 = rd32(r0 + r12);
    r2 = r12;
    wr32(r15, r12);
    r3 = rd32(r12 + 0x14u);
    r2 += r3;
    r1 = r2;
    wr32(r15, r2);
    r3 = rd32(r12 + 0x18u);
    r1 += r3;
    r5 = r1;
    wr32(r15, r1);
    (void)call_r4_r5_r6(0x8c04efa8u, r13, r5, rd32(r12 + 0x1cu));
    r2 = rd32(r15 + 0xcu);
    r5 = 0xffffffffu;
    wr32(r2 + 0xcu, r13);
    r3 = rd32(r15 + 0xcu);
    r3 += 0x10u;
    wr32(r15 + 0xcu, r3);
    r2 = rd32(r12 + 0x1cu);
    r1 = rd32(r15);
    r3 = r2;
    r13 += r2;
    r1 += r3;
    wr32(r15, r1);
    (void)call_r4_r5(0x8c01e97cu, r1, r5);
    r2 = rd32(r15 + 8u);
    r2 -= 1u;

LAB_8c026b82:
    r3 = r2;
    wr32(r15 + 8u, r2);
    if ((s32)r3 > 0) goto LAB_8c026b1e;
    r5 = 0xffffffffu;
    r4 = rd32(r9 + 0x10u);
    r4 += r9;
    (void)call_r4_r5(0x8c01e97cu, r4, r5);
    r0 = call_034ae0(0x8c034ae0u, r11, r13, param_fr6, param_fr7, param_fr8);
    r5 = r0;
    r0 = call_r4_r5(0x8c01a50cu, r11, r5);
    r5 = r0;
    r2 = rd32(r8);
    r2 += 1u;
    wr32(r8, r2);

LAB_8c026bac:
    r0 = 0xa4u;
    r4 = rd32(r10);
    r2 = rd32(r8);
    r3 = rd32(r0 + r4);
    if ((s32)r2 > (s32)r3) goto LAB_8c026bbc;
    goto LAB_8c026a08;

LAB_8c026bbc:
    r3 = 0x8c0c73d8u;
    if (r4 != r3) goto LAB_8c026be2;
    r1 = 0x8c0a72f0u;
    r0 = rd32(r1);
    r4 = r0;
    if (r0 != 1u) goto LAB_8c026bd4;
    wr32(0x8c0a72ecu, 1u);
    goto LAB_8c026be2;

LAB_8c026bd4:
    r0 = r4;
    if (r0 != 0xfu) goto LAB_8c026be2;
    wr32(0x8c0a72ecu, 4u);

LAB_8c026be2:
    return (s32)r5;
}
