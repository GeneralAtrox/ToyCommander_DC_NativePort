#include "tc_rt.h"

static TcArgs make_args(u32 a0, u32 a1, u32 a2)
{
    TcArgs a = {{0, 0, 0, 0},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0, 0, 0, 0, 0, 0, 0, 0},
                {0, 0, 0, 0}};
    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = a2;
    return a;
}

u32 fn_8c09c416(s32 param_1, s32 param_2, u32 param_3)
{
    u32 r14;
    u32 sp;
    u32 r13;
    u32 s0;
    u32 s1;
    u32 x;
    u32 m;
    u32 t;
    u32 p;
    s32 r3;
    TcArgs a;

    r14 = (u32)param_1;
    /* r15 after the prologue: 0x8cffe000 - 20 (saved r14 at entry-4) */
    sp = 0x8cffe000u - 20u;

    wr32(0x8cffe000u - 4u, r14);
    wr32(sp, (u32)param_2);
    wr32(sp + 4u, param_3);

    /* r3 = (param_2 + (param_2 < 0)) >> 1 (arithmetic) */
    r3 = param_2 + ((param_2 < 0) ? 1 : 0);
    r3 = r3 >> 1;
    wr32(r14 + 0x2b0u, (u32)r3);

    x = rd32(r14 + 0x10b0u);
    if (x != 0u) {
        a = make_args(x, 0u, 0u);
        (void)tc_call(0x8c04c1beu, &a);
    }

    /* r13 = ((u16 @0x1104) & 3) == 2 ? 2 : 1 */
    r13 = ((rd16(r14 + 0x1104u) & 3u) == 2u) ? 2u : 1u;

    wr32(sp - 4u, r13);
    a = make_args((u32)param_2, param_3, 0u);
    s0 = tc_call(0x8c09c3fcu, &a);

    a = make_args(s0, r13, 3u);
    s1 = tc_call(0x8c04c18cu, &a);
    wr32(r14 + 0x10b0u, s1);

    if (s1 != 0u) {
        x = (s1 + 31u) & 0xffffffe0u;
        wr32(r14 + 0x10acu, x);

        p = rd32(r14 + 0x10acu);
        m = rd32(r14 + 0x2b0u);
        a = make_args(p, 128u, m << 2);
        (void)tc_call(0x8c08ed9au, &a);

        if (r13 == 2u) {
            m = rd32(r14 + 0x2b0u);
            wr32(sp, m);
            t = (u32)((s32)(s16)rd16(r14 + 0x50u) + 1);
            p = rd32(r14 + 0x10acu);
            a = make_args(p + ((t * m) << 2), 128u, m << 2);
            (void)tc_call(0x8c08ed9au, &a);
        }
    }

    return rd32(r14 + 0x10b0u);
}
