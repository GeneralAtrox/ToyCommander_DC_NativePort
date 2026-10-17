#include "tc_rt.h"

static TcArgs make_args(u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs t;
    u32 i;

    t.r[0] = a0;
    t.r[1] = a1;
    t.r[2] = a2;
    t.r[3] = a3;
    for (i = 0u; i < 8u; i++) {
        t.fr[i] = 0.0f;
        t.s[i] = 0u;
    }
    for (i = 0u; i < 4u; i++) {
        t.rlo[i] = 0u;
    }
    return t;
}

static u32 ld16s(u32 addr)
{
    return (u32)(s32)(s16)rd16(addr);
}

static u32 ld16u(u32 addr)
{
    return (u32)rd16(addr);
}

static u32 ld8s(u32 addr)
{
    return (u32)(s32)(s8)rd8(addr);
}

u32 fn_8c09c188(s32 param_1, s32 param_2)
{
    u32 r14 = (u32)param_1;
    u32 r13 = (u32)param_2;
    u32 r12 = 0u;
    u32 r8 = 0u;
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = 0u;
    u32 r6 = 0u;
    u32 t = 0u;
    TcArgs args;
    u32 loc0 = 0x8cffdfe4u; /* @r15 */
    u32 loc1 = 0x8cffdfe8u; /* @(4,r15) */

    /* 0x8c09c194 */
    r3 = rd32(r14 + 0x10b4u);
    if (r3 == 0u) {
        /* 0x8c09c1a2 */
        r2 = 1u;
        r3 = rd32(r14 + 0x10acu);
        wr32(r14 + 0x104cu, r3);
        wr32(r14 + 0x10b4u, r2);
        r3 = ld16s(r14 + 0x50u) + 1u;
    } else {
        /* 0x8c09c1cc */
        r1 = ld16s(r14 + 0x50u) + 1u;
        r3 = ld16s(r14 + 0x52u);
        r1 = r3 * r1;
        r2 = rd32(r14 + 0x10acu);
        r3 = 0u;
        t = ((s32)r3 > (s32)r1) ? 1u : 0u;
        r1 = r1 + r3 + t;
        r1 = (u32)(((s32)r1) >> 1);
        r1 = r1 << 2;
        r1 = r1 + r2;
        wr32(r14 + 0x104cu, r1);
        wr32(r14 + 0x10b4u, r12);
        r3 = 0u - ld16s(r14 + 0x50u);
        r3 = r3 - 1u;
    }

    /* 0x8c09c1fa */
    wr32(r14 + 0x1084u, r3);
    if ((ld16u(r14 + 0x1104u) & 3u) != 2u) {
        /* 0x8c09c20a */
        wr32(r14 + 0x10b4u, r12);
        wr32(r14 + 0x1084u, r12);
    }

    /* 0x8c09c212 */
    r3 = rd32(r14 + 0x1100u);
    wr32(r14 + 0x1044u, r3);
    r3 = rd32(r14 + 0x1044u);
    r3 = r3 + 1u;
    wr32(r14 + 0x1044u, r3);
    r3 = r3 - 1u;
    r2 = ld8s(r3);
    r3 = rd32(r14 + 0x2a4u);
    r2 = r2 << 2;
    r2 = r2 << 1;
    r2 = r2 + r3;
    wr32(r14 + 0x1048u, r2);

    if (r13 != 0u) {
        /* 0x8c09c236 */
        r1 = ld16s(r13 + 0x28u);
        r2 = ld16s(r14 + 0x12u);
        r1 = r1 + r2;
        wr32(loc0, r1);
        r3 = ld16s(r13 + 0x26u);
        r2 = ld16s(r14 + 0x10u);
        r3 = r3 + r2;
        wr32(loc1, r3);
        r2 = rd32(r13 + 0x4u);
        wr32(r14 + 0x1054u, r2);
        r8 = r14 + 0x1054u;
        args = make_args(r13, r13, 0u, 0u);
        r0 = tc_call(0x8c08e470u, &args);
        /* 0x8c09c25a */
        r2 = rd32(loc1);
        r0 = r2 * r0;
        if ((s32)r0 < 0) {
            r0 = r0 + 3u;
        }
        r0 = (u32)(((s32)r0) >> 2) << 2;
        r3 = rd32(r8);
        r3 = r3 + r0;
        wr32(r8, r3);

        /* 0x8c09c272 */
        r3 = rd32(loc0);
        r0 = ld16s(r13 + 0x1cu);
        r3 = r3 * r0;
        r0 = r3;
        r8 = 0x1054u;
        r8 = r8 + r14;
        if ((s32)r0 < 0) {
            r0 = r0 + 3u;
        }
        r0 = (u32)(((s32)r0) >> 2) << 2;
        r2 = rd32(r8);
        r2 = r2 + r0;
        wr32(r8, r2);

        /* 0x8c09c292 */
        r0 = rd32(r13 + 0x4cu);
        if (r0 != 0xffffffffu) {
            /* 0x8c09c298 */
            r2 = rd32(r13 + 0x4cu);
            args = make_args(r13, r13, 0u, 0u);
            (void)tc_call(r2, &args);
        }

        /* 0x8c09c2a0 */
        r0 = rd32(r13 + 0x50u);
        if (r0 == 0xffffffffu) {
            /* 0x8c09c2a8 */
            return 0xFFFFFFFAu;
        }
    }

    /* 0x8c09c2c4 */
    if ((ld16u(r14 + 0x1104u) & 3u) != 1u) {
        /* 0x8c09c2d0 */
        r6 = rd32(r14 + 0x2b0u);
        r6 = r6 << 2;
        r4 = rd32(r14 + 0x104cu);
        args = make_args(r4, 0x80u, r6, 0u);
        (void)tc_call(0x8c08ed9a, &args);
    }

    /* 0x8c09c2e0 */
    r2 = rd32(r14 + 0x108cu);
    r4 = r12;
    if ((s32)r2 > 0) {
        /* 0x8c09c2ea */
        do {
            r3 = rd32(r14 + 0x105cu);
            r1 = r4 << 2;
            r1 = r1 << 1;
            r1 = r1 + r3;
            r2 = (u32)rd8(r14 + 0x59u);
            r2 = r2 << 2;
            r2 = r2 << 1;
            r4 = r4 + 1u;
            wr16(r1, (u16)r2);
            r3 = rd32(r14 + 0x108cu);
        } while ((s32)r4 < (s32)r3);
    }

    /* 0x8c09c30c */
    args = make_args(r14, r13, 0u, 0u);
    (void)tc_call(0x8c09c150u, &args);
    if (r13 != 0u) {
        /* 0x8c09c316 */
        r0 = rd32(r13 + 0x54u);
        if (r0 != 0xffffffffu) {
            /* 0x8c09c31e */
            r2 = rd32(r13 + 0x54u);
            args = make_args(r14, r13, 0u, 0u);
            (void)tc_call(r2, &args);
        }
    }

    /* 0x8c09c326 */
    return 0u;
}
