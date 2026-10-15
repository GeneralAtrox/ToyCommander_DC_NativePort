#include "tc_rt.h"

void fn_8c0569b8(u32 param_1)
{
    TcArgs args = {{0}};
    u32 value;

    if (param_1 == 0) {
        return;
    }
    value = rd32(param_1);
    if (value == 0) {
        return;
    }
    args.r[0] = value;
    tc_call(0x8c04f102u, &args);
    wr32(param_1, 0);
}
