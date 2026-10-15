#include "tc_rt.h"

void fn_8c05dff0(u32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    /* Entry r15 is not an input. Stack top is assumed here. */
    u32 sp = 0x8cffe000u;
    u32 base = (u32)param_4;
    u32 f = sp - 0xccu; /* push r13, push PR, then add #-196 */
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    wr32(f, param_1);
    wr32(f + 0x4u, param_2);
    wr32(f + 0x8u, param_3);

    a.r[0] = f + 0x1cu;
    a.r[1] = base + 0x1cu;
    a.r[2] = base + 0x40u;
    a.r[3] = base + 0x10u;
    (void)tc_call(0x8c05d814u, &a);

    {
        u32 v34 = rd32(base + 0x34u);
        u32 v38 = rd32(base + 0x38u);
        wr32(f + 0x7cu, v34);
        wr32(f + 0x80u, v38);
        wr32(f + 0x84u, rd32(base + 0x3cu));
    }

    a.r[0] = f + 0x88u;
    a.r[1] = base + 0x1cu;
    (void)tc_call(0x8c05d532u, &a);

    a.r[0] = f + 0x94u;
    a.r[1] = base + 0x28u;
    (void)tc_call(0x8c05d532u, &a);

    {
        u32 v1c = rd32(base + 0x1cu);
        u32 v20 = rd32(base + 0x20u);
        wr32(f + 0xa0u, v1c);
        wr32(f + 0xa4u, v20);
        wr32(f + 0xa8u, rd32(base + 0x24u));
        {
            u32 v28 = rd32(base + 0x28u);
            u32 v2c = rd32(base + 0x2cu);
            wr32(f + 0xacu, v28);
            wr32(f + 0xb0u, v2c);
        }
        wr32(f + 0xb4u, rd32(base + 0x30u));
    }

    a.r[0] = f + 0xb8u;
    a.r[1] = base + 0x34u;
    (void)tc_call(0x8c05d532u, &a);

    a.r[0] = rd32(f);
    a.r[1] = rd32(f + 0x4u);
    a.r[2] = rd32(f + 0x8u);
    a.r[3] = f + 0xcu;
    (void)tc_callf(0x8c05ddeeu, &a);
}
