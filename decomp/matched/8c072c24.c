#include "tc_rt.h"

static u32 call2(u32 target, u32 a0, u32 a1)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    a.r[0] = a0;
    a.r[1] = a1;
    return tc_call(target, &a);
}

static u32 call3(u32 target, u32 a0, u32 a1, u32 a2)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = a2;
    return tc_call(target, &a);
}

static u32 call4(u32 target, u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = a2;
    a.r[3] = a3;
    return tc_call(target, &a);
}

void fn_8c072c24(u32 param_1, s32 param_2, s32 param_3)
{
    /* r15 in the body: entry 0x8cffe000 - 0x1c (pushes) - 0x20 (frame) */
    const u32 fp = 0x8cffdfc4u;
    u32 r8;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r14;
    u32 g1;
    u32 g2;
    u32 g5;
    u32 p;
    u32 qn;
    u32 flag;
    u32 v;
    u32 fn;
    u32 ret;
    u32 a0;
    u32 a1;
    u32 r4v;
    s32 sh;

    r14 = sh4_r(14);
    r12 = param_1;
    r10 = (u32)param_2 + 8u;
    r8 = (u32)param_3;
    g1 = rd32(0x8c0fc39cu);
    wr32(fp, g1 + 8u);
    wr32(fp + 0xcu, 0u);
    r11 = (u32)rd16(r12);
    r12 += 4u;
    v = (u32)rd16(r12);
    g2 = rd32(0x8c0fc390u);
    r11 = (r11 << 4) + g2;
    r4v = (v << 4) + g2;
    wr32(fp + 4u, r4v);
    wr32(fp + 8u, 1u);
    r8 -= 2u;
    goto L_db6;

L_c6c:
    r12 += 4u;
    p = rd32(fp);
    r13 = r11;
    wr32(fp, p + 8u);
    r10 += 8u;
    flag = rd32(fp + 8u) ^ 1u;
    wr32(fp + 8u, flag);
    v = (u32)rd16(r12);
    g2 = rd32(0x8c0fc390u);
    qn = (v << 4) + g2;
    r11 = rd32(fp + 4u);
    wr32(fp + 4u, qn);
    sh = (s32)rd32(fp + 0xcu) >> 1;
    wr32(fp + 0xcu, (u32)sh);
    fn = rd32(0x8c0fc3f0u);
    ret = call4(fn, rd32(fp + 8u), r13, r11, rd32(fp + 4u));
    if (ret != 0u) {
        goto L_db4;
    }
    if (rd32(fp + 0xcu) != 0u) {
        goto L_ce4;
    }
    /* cb0 */
    v = (u32)rd16(r12 - 6u);
    fn = rd32(0x8c1127e4u);
    g5 = rd32(0x8c0fc394u);
    (void)call3(fn, fp + 0x18u, r10 - 0x10u, g5 + v * 12u);
    p = rd32(fp);
    a0 = rd32(p - 16u);
    a1 = rd32(p - 12u);
    wr32(fp + 0x10u, a0);
    wr32(fp + 0x14u, a1);

L_ce4:
    (void)call2(0x8c0583d2u, r13, fp + 0x10u);
    v = (u32)rd16(r12 - 2u);
    r4v = r10 - 8u;
    fn = rd32(0x8c1127e4u);
    g5 = rd32(0x8c0fc394u);
    (void)call3(fn, fp + 0x18u, r4v, g5 + v * 12u);
    p = rd32(fp);
    a0 = rd32(p - 8u);
    a1 = rd32(p - 4u);
    wr32(fp + 0x10u, a0);
    wr32(fp + 0x14u, a1);
    (void)call2(0x8c0583d2u, r11, fp + 0x10u);
    wr32(fp + 0xcu, 2u);

L_d30:
    v = (u32)rd16(r12 + 2u);
    fn = rd32(0x8c1127e4u);
    g5 = rd32(0x8c0fc394u);
    (void)call3(fn, fp + 0x18u, r10, g5 + v * 12u);
    p = rd32(fp);
    a0 = rd32(p);
    a1 = rd32(p + 4u);
    wr32(fp + 0x10u, a0);
    wr32(fp + 0x14u, a1);
    (void)call2(0x8c0583d2u, rd32(fp + 4u), fp + 0x10u);
    r8 -= 1u;
    if (r8 != 0u) {
        goto L_d78;
    }
    wr32(r14 - 0x20u, 0xf0000000u);
    goto L_dbe;

L_d78:
    p = rd32(fp);
    r12 += 4u;
    r4v = r11;
    wr32(fp, p + 8u);
    r10 += 8u;
    flag = rd32(fp + 8u) ^ 1u;
    wr32(fp + 8u, flag);
    v = (u32)rd16(r12);
    g2 = rd32(0x8c0fc390u);
    r11 = rd32(fp + 4u);
    qn = (v << 4) + g2;
    wr32(fp + 4u, qn);
    fn = rd32(0x8c0fc3f0u);
    ret = call4(fn, rd32(fp + 8u), r4v, r11, rd32(fp + 4u));
    if (ret == 0u) {
        goto L_d30;
    }
    wr32(r14 - 0x20u, 0xf0000000u);

L_db4:
    r8 -= 1u;

L_db6:
    if ((s32)r8 > 0) {
        goto L_c6c;
    }

L_dbe:
    p = rd32(fp);
    wr32(0x8c0fc39cu, p + 8u);
}
