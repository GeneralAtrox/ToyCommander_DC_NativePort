#include "tc_rt.h"

u32 fn_8c09c114(s32 param_1)
{
    TcArgs a = {{0, 0, 0, 0},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0, 0, 0, 0, 0, 0, 0, 0},
                {0, 0, 0, 0}};
    u32 base = (u32)param_1;
    u32 ret;
    u32 r3;

    /* bsr 0x8c09b3b0 with r4 = param_1, r5 = 0xa0000106 */
    a.r[0] = base;
    a.r[1] = 0xa0000106u;
    (void)tc_call(0x8c09b3b0u, &a);

    /* bsr 0x8c09b1ee with r4 = param_1 */
    a.r[0] = base;
    a.r[1] = 0;
    ret = tc_call(0x8c09b1eeu, &a);

    wr32(base + 0x10a8u, ret);
    r3 = rd32(base + 0x1044u);
    wr32(base + 0x1100u, r3);
    r3 = rd32(base + 0x1044u);
    r3 = r3 + ret;
    wr32(base + 0x1044u, r3);

    /* bsr 0x8c09b254 with r4 = [base+0x10a8], r5 = 3 */
    a.r[0] = rd32(base + 0x10a8u);
    a.r[1] = 3;
    ret = tc_call(0x8c09b254u, &a);

    wr32(base + 0x10f8u, ret);
    return 0;
}
