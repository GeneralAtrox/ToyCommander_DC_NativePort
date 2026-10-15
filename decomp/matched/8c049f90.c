#include "tc_rt.h"

void fn_8c049f90(void)
{
    TcArgs args = {0};
    u32 r0;

    if (rd32(0x8c0a7318u) == 0) {
        return;
    }
    do {
        args.r[1] = 0xffffffffu;
        args.r[0] = 0xffffffffu;
        r0 = tc_call(0x8c068a8eu, &args);
    } while (r0 == 0);
    tc_call(0x8c06aa06u, &args);
    wr32(0x8c0a7318u, 0);
}
