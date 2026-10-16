#include "tc_rt.h"

/* Call with integer arguments only. Returns the callee's r0. */
static u32 cr(u32 target, u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs a = { { a0, a1, a2, a3 },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return tc_call(target, &a);
}

/* Call to 0x8c0757c8: integer args r4..r7 and fr4. */
static void cf4(u32 target, u32 a0, u32 a1, u32 a2, u32 a3, f32 fr4)
{
    TcArgs a = { { a0, a1, a2, a3 },
                 { fr4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    (void)tc_call(target, &a);
}

void fn_8c071c18(u32 param_1, u32 param_2, u32 param_3, f32 param_fr4)
{
    /* r15 after the prologue: 0x8cffe000 - 7*4 - 0x98 */
    u32 sp = 0x8cffdf4cu;
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = 0u;
    u32 r5 = 0u;
    u32 r6 = 0u;
    u32 r7 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 r14 = sh4_r(14);

    /* prologue: saved registers (PR is not reachable from the API) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));
    sh4_set_r(14, r14);

    /* pre-loop set-up */
    wr32(sp + 0x18u, param_1);
    r4 = 0u;
    r2 = 0x8c0fc39cu;
    wr32(sp + 0x24u, param_2);
    wr32(sp + 0x2cu, param_3);
    r3 = rd32(r2) + 8u;
    wr32(sp + 0x1cu, r3);
    wr32(sp + 0x34u, 0u);
    r1 = sp + 0x38u;
    r3 = 0x8c0fc390u;
    wr32(sp + 0x4u, r1);
    r1 = r1 + 0x20u;
    wr32(sp + 0xcu, r1);
    r1 = r1 + 0x20u;
    wr32(sp + 0x10u, r1);
    r1 = rd32(sp + 0x18u);
    r5 = rd32(r3);
    r1 = ((u32)rd16(r1)) << 4;
    r1 = r5 + r1;
    r2 = r1;
    wr32(sp + 0x8u, r1);
    r6 = rd32(r2 + 0xcu);
    r4 = ((s32)r6 < 0) ? 4u : 0u;
    wr32(sp + 0x28u, r4);
    r2 = rd32(sp + 0x18u) + 4u;
    wr32(sp + 0x18u, r2);
    r3 = ((u32)rd16(r2)) << 4;
    r5 = r5 + r3;
    wr32(sp + 0u, r5);
    r3 = r5;
    r5 = rd32(r3 + 0xcu);
    r4 = rd32(sp + 0x28u) >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    r3 = 1u;
    r5 = r4;
    wr32(sp + 0x14u, r5);
    wr32(sp + 0x20u, r3);
    r2 = rd32(sp + 0x24u) + 8u;
    wr32(sp + 0x24u, r2);
    r3 = rd32(sp + 0x2cu) - 2u;
    goto L_2118;

L_cc8:
    r2 = rd32(sp + 0x1cu) + 8u;
    wr32(sp + 0x1cu, r2);
    r0 = rd32(sp + 0x20u) ^ 1u;
    wr32(sp + 0x20u, r0);
    r3 = rd32(sp + 0x24u) + 8u;
    wr32(sp + 0x24u, r3);
    r1 = rd32(sp + 0x18u) + 4u;
    wr32(sp + 0x18u, r1);
    r2 = rd32(sp + 0u);
    r10 = rd32(sp + 0x8u);
    wr32(sp + 0x8u, r2);
    r3 = ((u32)rd16(r1)) << 4;
    r2 = rd32(0x8c0fc390u);
    r3 = r3 + r2;
    wr32(sp + 0u, r3);
    r3 = rd32(sp + 0xcu);
    r4 = rd32(sp + 0x4u);
    wr32(sp + 0x4u, r3);
    wr32(sp + 0xcu, r4);
    r3 = rd32(sp + 0x34u);
    r3 = (r3 >> 1) | (r3 & 0x80000000u);
    wr32(sp + 0x34u, r3);
    r4 = rd32(sp + 0x14u);
    r3 = rd32(sp + 0u);
    r5 = rd32(r3 + 0xcu);
    r4 = r4 >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    r5 = r4;
    wr32(sp + 0x14u, r5);
    r0 = r5;
    if (r0 == 7u) {
        goto L_2114;
    }

    /* 8c071d24 */
    r3 = rd32(sp + 0x14u);
    if (r3 == 0u) {
        goto L_d44;
    }
    r3 = rd32(0x8c0fc3f8u);
    r5 = r10;
    r6 = rd32(sp + 0x8u);
    r7 = rd32(sp + 0u);
    r4 = rd32(sp + 0x20u);
    r0 = cr(r3, r4, r5, r6, r7);
    if (r0 == 0u) {
        goto L_d5a;
    }
    goto L_2114;

L_d44:
    r3 = rd32(0x8c0fc3f0u);
    r5 = r10;
    r6 = rd32(sp + 0x8u);
    r7 = rd32(sp + 0u);
    r4 = rd32(sp + 0x20u);
    r0 = cr(r3, r4, r5, r6, r7);
    if (r0 == 0u) {
        goto L_d5a;
    }
    goto L_2114;

L_d5a:
    r0 = rd32(sp + 0x34u);
    if ((r0 & 1u) != 0u) {
        goto L_d9a;
    }
    /* 8c071d64 */
    r6 = rd32(sp + 0x18u) - 8u;
    r1 = 0x8c0fc394u;
    r12 = rd32(sp + 0x4u);
    r0 = (u32)rd16(r6 + 2u);
    r6 = rd32(r1);
    r4 = r12;
    r5 = rd32(sp + 0x24u);
    r3 = r0;
    r0 = r0 << 1;
    r0 = r0 + r3;
    r0 = r0 << 2;
    r6 = r6 + r0;
    r5 = r5 - 0x10u;
    r2 = rd32(0x8c1127e4u);
    r4 = r12 + 0x18u;
    (void)cr(r2, r4, r5, r6, r7);
    r13 = rd32(sp + 0x1cu) - 0x10u;
    r5 = r12;
    (void)cr(0x8c055094u, rd32(r13), r5, r6, r7);
    r5 = r12 + 0xcu;
    (void)cr(0x8c055094u, rd32(r13 + 4u), r5, r6, r7);
    goto L_d9a;

L_d9a:
    r3 = rd32(sp + 0x34u);
    if ((r3 & 2u) != 0u) {
        goto L_dd8;
    }
    /* 8c071da2 */
    r6 = rd32(sp + 0x18u) - 4u;
    r2 = 0x8c0fc394u;
    r12 = rd32(sp + 0xcu);
    r0 = (u32)rd16(r6 + 2u);
    r6 = rd32(r2);
    r4 = r12;
    r5 = rd32(sp + 0x24u);
    r3 = r0;
    r0 = r0 << 1;
    r0 = r0 + r3;
    r0 = r0 << 2;
    r6 = r6 + r0;
    r1 = rd32(0x8c1127e4u);
    r5 = r5 - 0x8u;
    r4 = r12 + 0x18u;
    (void)cr(r1, r4, r5, r6, r7);
    r13 = rd32(sp + 0x1cu) - 0x8u;
    r5 = r12;
    (void)cr(0x8c055094u, rd32(r13), r5, r6, r7);
    r5 = r12 + 0xcu;
    (void)cr(0x8c055094u, rd32(r13 + 4u), r5, r6, r7);
    goto L_dd8;

L_dd8:
    r4 = 3u;
    wr32(sp + 0x34u, 3u);
    r0 = rd32(sp + 0x14u) & r4;
    if (r0 == 0u) {
        goto L_df8;
    }
    if (r0 == 1u) {
        goto L_ee6;
    }
    if (r0 == 2u) {
        goto L_f1c;
    }
    goto L_f2e;

L_df8:
    r4 = r10;
    r5 = rd32(sp + 0x4u);
    cf4(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    r4 = rd32(sp + 0x8u);
    r5 = rd32(sp + 0xcu);
    cf4(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    if (rd32(sp + 0x14u) != 0u) {
        goto L_f2e;
    }

L_e12:
    /* 8c071e12 */
    r6 = rd32(sp + 0x18u);
    r1 = 0x8c0fc394u;
    r0 = (u32)rd16(r6 + 2u);
    r13 = rd32(sp + 0x4u);
    r6 = rd32(r1);
    r3 = r0;
    r0 = r0 << 1;
    r0 = r0 + r3;
    r5 = rd32(sp + 0x24u);
    r2 = rd32(0x8c1127e4u);
    r0 = r0 << 2;
    r6 = r6 + r0;
    r4 = r13 + 0x18u;
    (void)cr(r2, r4, r5, r6, r7);
    r4 = rd32(sp + 0x1cu);
    r5 = r13;
    (void)cr(0x8c055094u, rd32(r4), r5, r6, r7);
    r4 = rd32(sp + 0x1cu);
    r5 = r13 + 0xcu;
    (void)cr(0x8c055094u, rd32(r4 + 4u), r5, r6, r7);
    r4 = rd32(sp + 0u);
    r5 = r13;
    cf4(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    r2 = rd32(sp + 0x2cu) - 1u;
    wr32(sp + 0x2cu, r2);
    if (r2 != 0u) {
        goto L_e5a;
    }
    goto L_208a;

L_e5a:
    r2 = rd32(sp + 0x1cu) + 8u;
    wr32(sp + 0x1cu, r2);
    r0 = rd32(sp + 0x20u) ^ 1u;
    wr32(sp + 0x20u, r0);
    r3 = rd32(sp + 0x24u) + 8u;
    wr32(sp + 0x24u, r3);
    r1 = rd32(sp + 0x18u) + 4u;
    wr32(sp + 0x18u, r1);
    r2 = rd32(sp + 0u);
    r10 = rd32(sp + 0x8u);
    wr32(sp + 0x8u, r2);
    r3 = ((u32)rd16(r1)) << 4;
    r2 = rd32(0x8c0fc390u);
    r3 = r3 + r2;
    wr32(sp + 0u, r3);
    r3 = rd32(sp + 0xcu);
    r4 = rd32(sp + 0x4u);
    wr32(sp + 0x4u, r3);
    wr32(sp + 0xcu, r4);
    r3 = rd32(sp + 0u);
    r4 = rd32(sp + 0x14u) >> 1;
    r5 = rd32(r3 + 0xcu);
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    r5 = r4;
    r3 = r5;
    wr32(sp + 0x14u, r5);
    if (r3 != 0u) {
        goto L_ec6;
    }
    /* 8c071eaa */
    r5 = r10;
    r6 = rd32(sp + 0x8u);
    r7 = rd32(sp + 0u);
    r2 = rd32(0x8c0fc3f0u);
    r4 = rd32(sp + 0x20u);
    r0 = cr(r2, r4, r5, r6, r7);
    if (r0 == 0u) {
        goto L_e12;
    }
    wr32(r14 - 0x40u, 0xf0000000u);
    goto L_2114;

L_ec6:
    r5 = r10;
    r6 = rd32(sp + 0x8u);
    r7 = rd32(sp + 0u);
    r3 = rd32(0x8c0fc3f8u);
    r4 = rd32(sp + 0x20u);
    r0 = cr(r3, r4, r5, r6, r7);
    if (r0 == 0u) {
        goto L_f2e;
    }
    wr32(r14 - 0x40u, 0xf0000000u);
    goto L_2114;

L_ee6:
    r5 = rd32(sp + 0x4u);
    r6 = rd32(sp + 0x8u);
    r7 = rd32(sp + 0xcu);
    (void)cr(0x8c071b88u, r10, r5, r6, r7);
    r5 = rd32(sp + 0xcu);
    r4 = rd32(sp + 0x8u);
    cf4(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    goto L_f2e;

L_f1c:
    r5 = rd32(sp + 0x4u);
    cf4(0x8c0757c8u, r10, r5, r6, r7, param_fr4);
    r5 = rd32(sp + 0xcu);
    r6 = r10;
    r7 = rd32(sp + 0x4u);
    (void)cr(0x8c071b88u, rd32(sp + 0x8u), r5, r6, r7);
    goto L_f2e;

L_f2e:
    /* 8c071f2e */
    wr32(sp + 0x28u, 1u);
    r1 = 0x8c0fc394u;
    r6 = rd32(sp + 0x18u);
    r13 = rd32(sp + 0x10u);
    r0 = (u32)rd16(r6 + 2u);
    r6 = rd32(r1);
    r4 = r13;
    r3 = rd32(0x8c1127e4u);
    r2 = r0;
    r0 = r0 << 1;
    r0 = r0 + r2;
    r5 = rd32(sp + 0x24u);
    r11 = rd32(sp + 0x14u);
    r0 = r0 << 2;
    r6 = r6 + r0;
    r4 = r13 + 0x18u;
    (void)cr(r3, r4, r5, r6, r7);
    r4 = rd32(sp + 0x1cu);
    r5 = r13;
    (void)cr(0x8c055094u, rd32(r4), r5, r6, r7);
    r4 = rd32(sp + 0x1cu);
    r5 = r13 + 0xcu;
    (void)cr(0x8c055094u, rd32(r4 + 4u), r5, r6, r7);
    r4 = rd32(sp + 0x2cu) - 1u;
    if (r4 == 0u) {
        goto L_fd2;
    }
    /* 8c071f6c */
    r4 = rd32(sp + 0x18u) + 4u;
    r4 = ((u32)rd16(r4)) << 4;
    r3 = rd32(0x8c0fc390u);
    r4 = r4 + r3;
    wr32(sp + 0x30u, r4);
    r5 = rd32(sp + 0x30u);
    r4 = rd32(sp + 0x14u) >> 1;
    r5 = rd32(r5 + 0xcu);
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    r5 = r4;
    wr32(sp + 0x14u, r5);
    if (r5 == 7u) {
        goto L_fd2;
    }
    r0 = rd32(sp + 0x20u) ^ 1u;
    r3 = rd32(sp + 0x14u);
    r4 = r0;
    if (r3 == 0u) {
        goto L_fbe;
    }
    r6 = rd32(sp + 0u);
    r7 = rd32(sp + 0x30u);
    r3 = rd32(0x8c0fc3f8u);
    r5 = rd32(sp + 0x8u);
    r0 = cr(r3, r4, r5, r6, r7);
    if (r0 == 0u) {
        wr32(sp + 0x28u, 0u);
    }
    goto L_fd2;

L_fbe:
    r6 = rd32(sp + 0u);
    r7 = rd32(sp + 0x30u);
    r1 = rd32(0x8c0fc3f0u);
    r5 = rd32(sp + 0x8u);
    r0 = cr(r1, r4, r5, r6, r7);
    if (r0 == 0u) {
        wr32(sp + 0x28u, 0u);
    }

L_fd2:
    /* 8c071fd2 */
    r12 = rd32(sp + 0x28u);
    r0 = r11;
    if (r0 == 2u) {
        goto L_200e;
    }
    if (r0 == 3u) {
        goto L_202e;
    }
    if (r0 == 4u) {
        goto L_2052;
    }
    if (r0 == 5u) {
        goto L_2066;
    }
    if (r0 == 6u) {
        goto L_2074;
    }
    /* 8c071fee */
    r5 = rd32(sp + 0x4u);
    r6 = rd32(sp + 0u);
    r7 = rd32(sp + 0x10u);
    (void)cr(0x8c071b88u, r10, r5, r6, r7);
    if (rd32(sp + 0x28u) == 0u) {
        (void)cr(0x8c075850u, r4, r5, r6, r7);
    }
    r5 = rd32(sp + 0x10u);
    r4 = rd32(sp + 0u);
    cf4(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    goto L_2080;

L_200e:
    /* 8c07200e */
    r4 = rd32(sp + 0u);
    r5 = rd32(sp + 0x10u);
    cf4(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    r5 = rd32(sp + 0xcu);
    r6 = rd32(sp + 0u);
    r7 = rd32(sp + 0x10u);
    (void)cr(0x8c071b88u, rd32(sp + 0x8u), r5, r6, r7);
    if (rd32(sp + 0x28u) != 0u) {
        goto L_2080;
    }
    (void)cr(0x8c075850u, r4, r5, r6, r7);
    goto L_2080;

L_202e:
    /* 8c07202e */
    r13 = rd32(sp + 0u);
    r11 = rd32(sp + 0x10u);
    r5 = rd32(sp + 0x4u);
    r6 = r13;
    r7 = r11;
    (void)cr(0x8c071b88u, r10, r5, r6, r7);
    r5 = rd32(sp + 0xcu);
    r6 = r13;
    r7 = r11;
    (void)cr(0x8c071b88u, rd32(sp + 0x8u), r5, r6, r7);
    r5 = r11;
    r4 = r13;
    cf4(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    goto L_2080;

L_2052:
    /* 8c072052 */
    r5 = rd32(sp + 0x10u);
    r6 = r10;
    r7 = rd32(sp + 0x4u);
    (void)cr(0x8c071b88u, rd32(sp + 0u), r5, r6, r7);
    if (rd32(sp + 0x28u) == 0u) {
        (void)cr(0x8c075850u, r4, r5, r6, r7);
    }

L_2066:
    /* 8c072066 */
    r5 = rd32(sp + 0x10u);
    r6 = rd32(sp + 0x8u);
    r7 = rd32(sp + 0xcu);
    (void)cr(0x8c071b88u, rd32(sp + 0u), r5, r6, r7);
    goto L_2080;

L_2074:
    /* 8c072074 */
    r5 = rd32(sp + 0x10u);
    r6 = r10;
    r7 = rd32(sp + 0x4u);
    (void)cr(0x8c071b88u, rd32(sp + 0u), r5, r6, r7);
    r12 = 1u;
    goto L_2080;

L_2080:
    /* 8c072080 */
    r3 = rd32(sp + 0x2cu) - 1u;
    wr32(sp + 0x2cu, r3);
    if (r3 != 0u) {
        goto L_2098;
    }

L_208a:
    /* 8c07208a */
    wr32(r14 - 0x40u, 0xf0000000u);
    goto L_2124;

L_2098:
    /* 8c072098 */
    r2 = rd32(sp + 0x1cu) + 8u;
    wr32(sp + 0x1cu, r2);
    r0 = rd32(sp + 0x20u) ^ 1u;
    wr32(sp + 0x20u, r0);
    r3 = rd32(sp + 0x24u) + 8u;
    wr32(sp + 0x24u, r3);
    r1 = rd32(sp + 0x18u) + 4u;
    wr32(sp + 0x18u, r1);
    r2 = rd32(sp + 0u);
    r10 = rd32(sp + 0x8u);
    wr32(sp + 0x8u, r2);
    r2 = rd32(sp + 0x30u);
    wr32(sp + 0u, r2);
    r2 = rd32(sp + 0xcu);
    r4 = rd32(sp + 0x4u);
    wr32(sp + 0x4u, r2);
    r2 = rd32(sp + 0x10u);
    wr32(sp + 0xcu, r2);
    wr32(sp + 0x10u, r4);
    if (r12 == 0u) {
        goto L_20e8;
    }
    wr32(r14 - 0x40u, 0xf0000000u);
    if (rd32(sp + 0x28u) != 0u) {
        goto L_2114;
    }
    if (rd32(sp + 0x14u) == 7u) {
        goto L_2114;
    }
    goto L_f2e;

L_20e8:
    /* 8c0720e8 */
    if (rd32(sp + 0x14u) != 0u) {
        goto L_f2e;
    }
    goto L_e12;

L_2114:
    /* 8c072114 */
    r3 = rd32(sp + 0x2cu) - 1u;

L_2118:
    /* 8c072118 */
    r2 = r3;
    wr32(sp + 0x2cu, r3);
    if ((s32)r2 > 0) {
        goto L_cc8;
    }

L_2124:
    /* 8c072124 */
    r1 = rd32(sp + 0x1cu) + 8u;
    wr32(0x8c0fc39cu, r1);
    return;
}
