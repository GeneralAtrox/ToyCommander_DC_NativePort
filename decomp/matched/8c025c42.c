#include "tc_rt.h"

void fn_8c025c42(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 v;

    tc_call(0x8c04b23cu, &args);
    tc_call(0x8c049820u, &args);

    v = rd32(0x8c0a4110u);
    v = v & 0xfffffe7fu;
    wr32(0x8c0a4110u, v);

    if (rd32(0x8c0a7788u) == 2u) {
        args.r[0] = 1u;
        tc_call(0x8c04c048u, &args);
    }
}
