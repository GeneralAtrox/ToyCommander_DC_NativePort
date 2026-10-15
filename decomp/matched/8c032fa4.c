#include "tc_rt.h"

u32 fn_8c032fa4(s32 param_1)
{
    TcArgs args = {0};
    /* r15 at entry is 0x8cffe000; sts.l PR,@-r15 and add #-0x2c,r15 leave it 0x30 lower */
    u32 base = 0x8cffe000u - 0x30u;
    u32 r0;

    wr32(base, (u32)param_1);
    r0 = tc_call(0x8c032dd4u, &args);
    if (r0 != 0u && rd32(base) == 0u) {
        return 1u;
    }

    /* copy the 10-byte "TOY_COMM." header from the game image into the local at base+0x1c */
    wr32(base + 0x1cu, rd32(0x8c09fb08u));
    wr32(base + 0x20u, rd32(0x8c09fb0cu));
    wr16(base + 0x24u, rd16(0x8c09fb10u));

    args.r[0] = base + 0x1cu;
    args.r[1] = 0x8c0a72a4u;
    (void)tc_call(0x8c0682e4u, &args);

    wr32(base, 0u);
    wr32(base + 0x18u, 0u);
    wr32(base + 0x14u, 0x8c0327c0u);
    wr32(base + 0x10u, 0u);
    wr32(base + 0xcu, 384u);
    wr32(base + 0x8u, 0x8c0d5298u);

    /* six stack arguments pushed below base: s5 at base-4 down to s0 at base-24 */
    wr32(base - 4u, rd32(base));
    wr32(base - 8u, rd32(base + 0x18u));
    wr32(base - 12u, rd32(base + 0x14u));
    wr32(base - 16u, rd32(base + 0x10u));
    wr32(base - 20u, rd32(base + 0xcu));
    wr32(base - 24u, rd32(base + 0x8u));

    args.r[0] = rd32(0x8c0a7298u);
    args.r[1] = base + 0x1cu;
    args.r[2] = 0x8c09fb14u;
    args.r[3] = 0x8c09fb24u;
    args.s[0] = rd32(base - 24u);
    args.s[1] = rd32(base - 20u);
    args.s[2] = rd32(base - 16u);
    args.s[3] = rd32(base - 12u);
    args.s[4] = rd32(base - 8u);
    args.s[5] = rd32(base - 4u);
    args.s[6] = rd32(base);
    args.s[7] = rd32(base + 4u);
    r0 = tc_call(0x8c0675e0u, &args);

    wr32(base + 4u, r0);
    return r0;
}
