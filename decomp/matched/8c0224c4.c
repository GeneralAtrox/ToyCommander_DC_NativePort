#include "tc_rt.h"

void fn_8c0224c4(s32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 r0;
    u32 r3;

    if (param_1 != 0) {
        args.r[0] = (u32)param_1;
        r0 = tc_call(0x8c018bd0u, &args);
        r3 = rd32(0x8c0c78a0u);
        wr32(r3 + 0x7cu, r0 + 0x24u);
    }
}
