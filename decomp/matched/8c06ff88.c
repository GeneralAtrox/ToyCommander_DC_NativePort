#include "tc_rt.h"

void fn_8c06ff88(u32 param_1, u32 param_2, u32 param_3)
{
    /* r15 at entry is 0x8cffe000; after 4 pushes and add #-0xc: */
    const u32 sp = 0x8cffdfe4u;
    TcArgs a = {0};
    u32 g34;
    u32 nv;
    u32 iv;
    u32 t6;
    u32 x;
    u32 p0;
    u32 p1;
    u32 g28;
    u32 g2c;
    u32 g30;
    u32 gf0;
    u32 gf4;
    u32 g38;

    /* prologue: mov.l r13,@-r15; mov.l r12,@-r15; mov.l r11,@-r15 (PR push not reproduced) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));

    wr32(sp + 0u, param_2);
    wr32(sp + 8u, param_3);
    wr32(sp + 4u, param_1);

    g34 = rd32(0x8c110d34u);
    t6 = rd32(param_2 + 0xcu);
    nv = g34 >> 1;
    if ((s32)t6 < 0) {
        nv |= 4u;
    }
    wr32(0x8c110d34u, nv);

    a.r[0] = g34;
    a.r[1] = 0u;
    a.r[2] = nv;
    a.r[3] = 0u;
    iv = tc_call(0x8c06fe52u, &a);

    g38 = rd32(0x8c110d38u);
    wr32(0x8c110d38u, g38 ^ 1u);

    p0 = rd32(param_2 + 4u);
    p1 = rd32(param_2 + 0u);
    g28 = rd32(0x8c110d28u);
    wr32(g28 + 0u, p1);
    wr32(g28 + 4u, p0);
    p0 = rd32(param_2 + 0xcu);
    p1 = rd32(param_2 + 8u);
    wr32(g28 + 8u, p1);
    wr32(g28 + 0xcu, p0);

    g2c = rd32(0x8c110d2cu);
    wr32(0x8c110d28u, g2c);
    g30 = rd32(0x8c110d30u);
    wr32(0x8c110d2cu, g30);
    wr32(0x8c110d30u, g28);

    gf0 = rd32(0x8c110cf0u);
    x = rd32(0x8c110cecu);
    wr32(0x8c110cecu, gf0);
    gf4 = rd32(0x8c110cf4u);
    wr32(0x8c110cf0u, gf4);
    wr32(0x8c110cf4u, x);

    p0 = rd32(param_3 + 0u);
    p1 = rd32(param_3 + 4u);
    wr32(x + 0u, p0);
    wr32(x + 4u, p1);
    p0 = rd32(param_3 + 8u);
    wr32(x + 8u, p0);
    wr32(x + 0xcu, param_1);

    if (iv == 0u) {
        /* bt/s taken: tail of the function */
        if (nv == 0u) {
            a.r[0] = rd32(0x8c110d30u);
            a.r[1] = x;
            (void)tc_call(0x8c07579c, &a);
            wr32(0x8c0a899c, 0x8c06fdc6u);
        }
    } else {
        wr32(sh4_r(14) - 0x20u, 0xf0000000u);
        if (rd32(0x8c110d34u) == 7u) {
            wr32(0x8c0a899c, 0x8c07004eu);
        }
    }
}
