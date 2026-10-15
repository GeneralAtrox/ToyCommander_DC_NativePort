#include "tc_rt.h"

void fn_8c037f50(void)
{
    const u32 g1 = 0x8c0d5520u;
    const u32 g2 = 0x8c0d5554u;
    const u32 g3 = 0x8c0d5588u;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    /* 8c037f54..8c037f58: jsr 8c0113a8, no argument registers */
    tc_call(0x8c0113a8u, &args);

    /* 8c037f5a..8c037f60: r4 = g1, r5 = 0x34, jsr 8c04eed8 */
    args.r[0] = g1;
    args.r[1] = 0x34u;
    tc_call(0x8c04eed8u, &args);

    /* 8c037f62..8c037f8c: stores into g1 block */
    wr32(g1, 0x13u);
    wrf32(g1 + 12u, 0.0f);
    wrf32(g1 + 8u, 0.0f);
    wrf32(g1 + 4u, 1.0f);
    wrf32(g1 + 24u, 0.0f);
    wrf32(g1 + 20u, 0.0f);
    wrf32(g1 + 16u, 1.0f);

    /* 8c037f88..8c037f8e: r4 = g2, r5 = 0x34, jsr 8c04eed8 */
    args.r[0] = g2;
    args.r[1] = 0x34u;
    tc_call(0x8c04eed8u, &args);

    /* 8c037f92..8c037fb8: stores into g2 block */
    wr32(g2, 0x13u);
    wrf32(g2 + 12u, 0.0f);
    wrf32(g2 + 8u, 1.0f);
    wrf32(g2 + 4u, 1.0f);
    wrf32(g2 + 24u, 0.0f);
    wrf32(g2 + 20u, 1.0f);
    wrf32(g2 + 16u, 1.0f);

    /* 8c037fb6..8c037fba: r4 = g3, r5 = 0x34, jsr 8c04eed8 */
    args.r[0] = g3;
    args.r[1] = 0x34u;
    tc_call(0x8c04eed8u, &args);

    /* 8c037fbe..8c037fea: stores into g3 block, including fmov at r0+r6 = g3 + 0x2c */
    wr32(g3, 0x1bu);
    wrf32(g3 + 12u, 0.0f);
    wrf32(g3 + 8u, 0.0f);
    wrf32(g3 + 4u, 0.0f);
    wrf32(g3 + 24u, 0.0f);
    wrf32(g3 + 20u, 0.0f);
    wrf32(g3 + 16u, 0.0f);
    wrf32(g3 + 0x2cu, 1.0f);
}
