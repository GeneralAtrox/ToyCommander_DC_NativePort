#include "tc_rt.h"

/* Frame of the original: r15 = 0x8cffe000 - 0x60 after the prologue. Locals live in guest memory. */

static u32 fl(u32 off)
{
    return rd32(0x8cffdfa0u + off);
}

static void fs(u32 off, u32 v)
{
    wr32(0x8cffdfa0u + off, v);
}

static u32 sar1(u32 x)
{
    return (u32)(((s32)x) >> 1);
}

static u32 sx8(u32 addr)
{
    return (u32)(s32)(s8)rd8(addr);
}

static u32 sx16(u32 addr)
{
    return (u32)(s32)(s16)rd16(addr);
}

static u32 shad_u(u32 x, u32 n)
{
    u32 m = n & 0x1fu;
    if ((s32)n >= 0) {
        return x << m;
    }
    if (m == 0u) {
        return (((s32)x) < 0) ? 0xffffffffu : 0u;
    }
    return (u32)(((s32)x) >> (32u - m));
}

void fn_8c09de06(s32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6, s32 param_7, u32 param_8, s32 param_9, s32 param_10)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r9;
    u32 r10;
    u32 r13;
    u32 r14;
    u32 cnt;
    TcArgs a = {0};

    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)param_8;
    (void)param_9;
    (void)param_10;

    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r13 = sh4_r(13);
    r14 = sh4_r(14);

    fs(0x0c, (u32)param_1);
    fs(0x14, (u32)param_2);
    fs(0x10, (u32)param_3);
    r3 = fl(0x0c);
    r2 = rd32(r3 + 0x2b0u);
    fs(0x34, r2);
    a.r[0] = 0xff00001cu;
    (void)tc_call(0x8c09ce34u, &a);
    r2 = fl(0x0c);
    r3 = rd32(r2 + 0x1088u);
    fs(0x18, r3);
    fs(0x24, 0u);
    goto L_e0d6;

L_de54:
    r3 = fl(0x14);
    r1 = fl(0x10);
    if ((s32)r3 >= (s32)r1) {
        goto L_de7a;
    }
    r3 = fl(0x14);
    fs(0x10, r3);
    r2 = fl(0x0c);
    r3 = rd32(r2 + 0x2a0u);
    r2 = rd32(r2 + 0x2b0u);
    r1 = r2 * r3;
    r3 = fl(0x10);
    r1 = r3 * r1;
    fs(0x60, r1);

L_de7a:
    r2 = fl(0x14);
    r3 = fl(0x10);
    r2 = r2 - r3;
    fs(0x14, r2);
    r1 = fl(0x0c);
    r2 = rd32(r1 + 0x2a0u);
    r3 = r2 * r3;
    r2 = fl(0x18);
    r3 = r3 << 3;
    r3 = r3 + r2;
    fs(0x08, r3);
    for (;;) {
        for (cnt = 0u; cnt < 8u; cnt++) {
            r2 = fl(0x08) - 4u;
            fs(0x08, r2);
            wr32(r2, 0u);
        }
        if (fl(0x08) == fl(0x18)) {
            break;
        }
    }
    r3 = 0u;
    goto L_e0b0;

L_dee4:
    r1 = fl(0x18);
    r3 = 0u;
    fs(0x08, r1);
    fs(0x28, r3);
    goto L_e08c;

L_deee:
    r3 = fl(0x0c);
    r4 = fl(0x1c);
    r5 = r3;
    fs(0x00, r3);
    r5 = sx16(r5 + 0x54u);
    r3 = r5;
    fs(0x30, r3);
    fs(0x40, 0xffffffffu);
    r5 = r5 << 3;
    r2 = fl(0x00);
    r3 = rd32(r2 + 0x105cu);
    r5 = r5 + r3;
    fs(0x04, r3);
    fs(0x38, r5);
    r2 = fl(0x00);
    r3 = rd32(r2 + 0x1098u);
    if (r3 != r4) {
        goto L_df40;
    }
    r1 = fl(0x00);
    r0 = sx16(r1 + 0x14u);
    r3 = r1;
    r1 = r0;
    r0 = rd32(r3 + 0x2a0u);
    a.r[0] = r4;
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    r0 = tc_call(0x8c067d18u, &a);
    r3 = fl(0x00);
    r2 = sx16(r3 + 0x54u);
    r4 = r2 * r4;
    r0 = r0 - r4;
    fs(0x30, r0);

L_df40:
    r3 = 0u;
    fs(0x2c, r3);
    goto L_e018;

L_df50:
    r4 = sx8(r10);
    r0 = sx8(r10);
    r10 = r10 + 1u;
    r4 = sar1(r4);
    r4 = r4 << 2;
    if ((r0 & 1u) == 0u) {
        goto L_df6a;
    }
    r3 = sx8(r9);
    r9 = r9 + 1u;
    r2 = fl(0x00);
    r3 = r3 << 2;
    r10 = rd32(r2 + 0x2a4u);
    r3 = r3 << 1;
    r10 = r10 + r3;

L_df6a:
    r3 = sx8(r10);
    r4 = r4 << 1;
    r3 = sar1(r3);
    fs(0x20, r3);
    r0 = sx8(r10);
    r10 = r10 + 1u;
    if ((r0 & 1u) == 0u) {
        goto L_df86;
    }
    r3 = sx8(r9);
    r9 = r9 + 1u;
    r1 = fl(0x00);
    r3 = r3 << 2;
    r10 = rd32(r1 + 0x2a4u);
    r3 = r3 << 1;
    r10 = r10 + r3;

L_df86:
    r3 = fl(0x20);
    if (r3 != 0u) {
        goto L_dfb6;
    }
    r3 = fl(0x40);
    if (r3 != r4) {
        goto L_dfb6;
    }
    r1 = fl(0x04);
    r3 = 0xf0u;
    r0 = rd8(r1 + 2u);
    if ((s32)r0 >= (s32)r3) {
        goto L_dfb6;
    }
    r1 = fl(0x04);
    r1 = r1 - 8u;
    fs(0x04, r1);
    r3 = fl(0x00);
    r2 = rd32(r3 + 0x2a0u);
    r0 = sx8(r1 + 2u);
    r2 = r2 >> 2;
    r0 = r0 + r2;
    wr8(r1 + 2u, (u8)r0);
    goto L_e00c;

L_dfb6:
    r1 = 0x2a0u;
    r2 = fl(0x04);
    wr16(r2, (u16)r4);
    r0 = fl(0x00);
    r3 = fl(0x04);
    r0 = rd32(r0 + r1);
    r0 = r0 >> 2;
    wr8(r3 + 2u, (u8)r0);
    fs(0x40, r4);
    r3 = fl(0x20);
    if (r3 == 0u) {
        goto L_e00c;
    }
    a.r[0] = fl(0x00);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    r0 = tc_call(0x8c09dc34u, &a);
    fs(0x3c, r0);
    a.r[0] = fl(0x00);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    r0 = tc_call(0x8c09dc34u, &a);
    r4 = r0;
    r0 = fl(0x20);
    r4 = r4 - 1u;
    if (r0 != 2u) {
        goto L_dfee;
    }
    r4 = r4 + 1u;
    r2 = fl(0x00);
    r3 = rd32(r2 + 0x1084u);
    r4 = r4 + r3;

L_dfee:
    r2 = fl(0x00);
    r3 = rd32(r2 + 0x2b0u);
    r2 = fl(0x3c);
    r4 = r3 * r4;
    r3 = fl(0x04);
    r2 = sar1(r2);
    r0 = sx16(r3);
    r0 = r0 | 1u;
    wr16(r3, (u16)r0);
    r3 = fl(0x04);
    r4 = r4 + r2;
    r4 = r4 << 2;
    wr32(r3 + 4u, r4);

L_e00c:
    r3 = fl(0x04) + 8u;
    fs(0x04, r3);
    r2 = fl(0x2c) + 1u;
    fs(0x2c, r2);

L_e018:
    r1 = fl(0x2c);
    r3 = fl(0x30);
    if ((s32)r1 < (s32)r3) {
        goto L_df50;
    }
    goto L_e044;

L_e02e:
    r3 = fl(0x00);
    r2 = fl(0x04);
    r1 = rd8(r3 + 0x59u);
    r1 = r1 << 3;
    wr16(r2, (u16)r1);
    r3 = fl(0x04) + 8u;
    fs(0x04, r3);

L_e044:
    r1 = fl(0x04);
    r2 = fl(0x38);
    if (r1 != r2) {
        goto L_e02e;
    }

    r4 = fl(0x00);
    r5 = 0x8cffdfa8u;
    r2 = fl(0x30);
    r3 = rd32(r4 + 0x2a0u);
    r4 = r2 * r3;
    r2 = r4;
    fs(0x00, r4);
    r3 = fl(0x78);
    r3 = 0u - r3;
    r2 = shad_u(r2, r3);
    r3 = fl(0x74);
    r2 = shad_u(r2, r3);
    fs(0x04, r2);
    r1 = fl(0x00);
    r1 = sar1(r1);
    fs(0x00, r1);
    r7 = fl(0x70) - r2;
    r6 = fl(0x34) - r1;
    a.r[0] = fl(0x0c);
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);
    (void)tc_call(0x8c09f2acu, &a);
    r2 = fl(0x28) + 1u;
    fs(0x28, r2);

L_e08c:
    r1 = fl(0x28);
    r3 = fl(0x10);
    if ((s32)r1 >= (s32)r3) {
        goto L_e098;
    }
    goto L_deee;

L_e098:
    r3 = fl(0x00);
    r4 = fl(0x60);
    r4 = r4 - r3;
    r4 = r4 << 2;
    r14 = r14 - r4;
    r13 = r13 - r4;
    wr32(fl(0x0c) + 0x1058u, r14);
    r3 = fl(0x1c) + 1u;

L_e0b0:
    r1 = r3;
    fs(0x1c, r3);
    r2 = fl(0x6c);
    if ((s32)r1 >= (s32)r2) {
        goto L_e0c0;
    }
    goto L_dee4;

L_e0c0:
    r3 = fl(0x0c);
    r4 = fl(0x7c);
    r4 = r4 << 2;
    r14 = r14 + r4;
    wr32(r3 + 0x1058u, r14);
    r13 = r13 + r4;
    r3 = fl(0x24) + 1u;
    fs(0x24, r3);

L_e0d6:
    r1 = fl(0x24);
    r2 = fl(0x68);
    if ((s32)r1 >= (s32)r2) {
        goto L_e0e4;
    }
    goto L_de54;

L_e0e4:
    a.r[0] = 0xff00001cu;
    (void)tc_call(0x8c09ce34u, &a);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);
}
