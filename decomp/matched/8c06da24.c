#include "tc_rt.h"

u32 fn_8c06da24(s32 param_1)
{
    u32 base = (u32)param_1;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};

    wr32(base + 0x218u, 0u);
    wr32(base + 0x21cu, 0u);

    if ((rd8(base + 0xbau) & 0x40u) == 0u) {
        if (rd32(base + 0x14u) != 0u) {
            a.r[0] = (u32)(s32)(s8)rd8(base + 0x238u);
            (void)tc_call(0x8c04a65eu, &a);

            a.r[0] = (u32)(s32)(s8)rd8(base + 0x239u);
            (void)tc_call(0x8c04a65eu, &a);
        }
    }

    return 0u;
}
