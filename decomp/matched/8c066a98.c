#include "tc_rt.h"

void fn_8c066a98(u32 param_1)
{
    TcArgs args;
    s32 idx;
    u32 mask;
    u32 count;
    u32 bits;

    idx = (s32)param_1;
    if (idx < 0 || idx >= 4) {
        return;
    }

    /* r4 = 48 * param_1 + 0x8c0fd7c8, r5 = 0x30 */
    args.r[0] = param_1 * 48u + 0x8c0fd7c8u;
    args.r[1] = 0x30u;
    tc_call(0x8c04eed8u, &args);

    mask = ~((u32)1 << (param_1 & 0x1fu));

    count = rd32(0x8c0fd88cu);
    wr32(0x8c0fd88cu, count + 0xffffffffu);

    bits = rd32(0x8c0fd890u);
    wr32(0x8c0fd890u, bits & mask);
}
