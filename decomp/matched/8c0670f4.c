#include "tc_rt.h"

u32 fn_8c0670f4(void)
{
    TcArgs a = {0};
    u32 ret;

    /* 8c0670f8..8c067100: r4 = r13 = 0x8c0fd894, r5 = 0x1850, jsr 8c04eed8 */
    a.r[0] = 0x8c0fd894u;
    a.r[1] = 0x1850u;
    (void)tc_call(0x8c04eed8u, &a);

    /* 8c067102..8c067132: stores relative to 0x8c0fd894 */
    wr32(0x8c0fd894u + 4u, 1u);
    wr32(0x8c0fd894u + 8u, 2u);
    wr32(0x8c0fd894u + 0x614u + 4u, 7u);
    wr32(0x8c0fd894u + 0x614u + 8u, 8u);
    wr32(0x8c0fd894u + 0xc28u + 4u, 0xdu);
    wr32(0x8c0fd894u + 0xc28u + 8u, 0xeu);
    wr32(0x8c0fd894u + 0x123cu + 4u, 0x13u);
    wr32(0x8c0fd894u + 0x123cu + 8u, 0x14u);

    /* 8c067132..8c067138: r4 = r13 = 0x8c0ff0e4, r5 = 0x2e0, jsr 8c04eed8 */
    a.r[0] = 0x8c0ff0e4u;
    a.r[1] = 0x2e0u;
    (void)tc_call(0x8c04eed8u, &a);

    /* 8c06713a..8c067168: stores relative to 0x8c0ff0e4 */
    wr32(0x8c0ff0e4u, 0u);
    wr32(0x8c0ff0e4u + 0x5cu, 1u);
    wr32(0x8c0ff0e4u + 0xb8u, 2u);
    wr32(0x8c0ff0e4u + 0x114u, 3u);
    wr32(0x8c0ff0e4u + 0x170u, 4u);
    wr32(0x8c0ff0e4u + 0x1ccu, 5u);
    wr32(0x8c0ff0e4u + 0x228u, 6u);
    wr32(0x8c0ff0e4u + 0x284u, 7u);

    /* 8c06716c..8c067172: r4 = 0xf, r5 = 0xff, r6 = 0x8c0ff3c4, r7 = 0x8c0670c0, jsr 8c0b0780 */
    a.r[0] = 0xfu;
    a.r[1] = 0xffu;
    a.r[2] = 0x8c0ff3c4u;
    a.r[3] = 0x8c0670c0u;
    ret = tc_call(0x8c0b0780u, &a);

    /* 8c067176..8c06717a: tst r0,r0; movt r0 */
    return (ret == 0u) ? 1u : 0u;
}
