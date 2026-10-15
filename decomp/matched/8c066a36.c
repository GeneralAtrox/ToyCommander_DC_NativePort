#include "tc_rt.h"

u32 fn_8c066a36(u32 param_1)
{
    u32 i = 0;
    u32 p = 0x8c0fd7c8u;
    u32 bit;

    for (;;) {
        if (rd32(p + 0x28u) == 0) {
            TcArgs a = { { p, 0x30u, 0u, 0u }, { 0 } };
            (void)tc_call(0x8c04eed8u, &a);
            bit = 1u << i;
            wr32(p + 0x2cu, param_1);
            wr32(p + 0x28u, 1u);
            wr32(0x8c0fd88cu, rd32(0x8c0fd88cu) + 1u);
            wr32(0x8c0fd890u, rd32(0x8c0fd890u) | bit);
            return i;
        }
        i++;
        p += 0x30u;
        if (i >= 4u) {
            return 0xffffffffu;
        }
    }
}
