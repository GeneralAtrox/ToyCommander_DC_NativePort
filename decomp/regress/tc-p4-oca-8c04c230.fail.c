#include "tc_rt.h"

/* The path the vectors reach (10 of 23 blocks): the operand-cache address array 0xf4000000..0xf4003fe0 cleared
 * (every 0x20 bytes, two stores per pass), then a poll loop that ends when 8c04c1f0 returns nonzero. The branch
 * for a 8c06cbe4 result of 0x67..0x69 (8c04c2c0) is not reached without a hint for the index 8c0df1e4 and is only
 * an early return here. */
u32 fn_8c04c230(s32 param_1)
{
    TcArgs args = { { 0 } };
    u32 a = 0;
    u32 r0;

    do {
        wr32(a | 0xf4000000u, 0);
        wr32((a + 0x20u) | 0xf4000000u, 1); /* broken control: the second store writes 1 */
        a += 0x40u;
    } while (a < 0x4000u);
    args.r[0] = rd32((u32)param_1 + 0x10u);
    tc_call(0x8c06dd5eu, &args);
    for (;;) {
        args.r[0] = rd32(0x8c0df1d4u + (rd32(0x8c0df1e4u) << 2));
        r0 = tc_call(0x8c06cbe4u, &args);
        if (r0 == 0x67u || r0 == 0x68u || r0 == 0x69u) {
            return 0;
        }
        if (tc_call(0x8c04c1f0u, &args) != 0) {
            return 0;
        }
    }
}
