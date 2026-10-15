#include "tc_rt.h"

void fn_8c01ead8(u32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 base = (u32)param_2;
    u32 r1;
    u32 r2;

    /* r5 (param_2) is never modified by the original, so it stays set for every call. */
    args.r[1] = (u32)param_2;

    if (rd32(base + 0x34) != 0) {
        if ((rd8(base + 0x30) & 1) != 0) {
            args.r[0] = (u32)param_2;
            (void)tc_callf(0x8c061498, &args);

            args.r[0] = rd32(base + 0x34) + 0xc;
            (void)tc_callf(0x8c061c58, &args);

            args.r[0] = param_1;
            (void)tc_call(0x8c061488, &args);
            return;
        }
        r2 = rd32(base + 0x24);
        r1 = rd32(base + 0x28);
        wr32(param_1, r2);
        wr32(param_1 + 4, r1);
        r2 = rd32(base + 0x2c);
        wr32(param_1 + 8, r2);
    }
}
