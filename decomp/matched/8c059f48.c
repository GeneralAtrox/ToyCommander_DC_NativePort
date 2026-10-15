#include "tc_rt.h"

void fn_8c059f48(u32 param_r4)
{
    TcArgs args = {0};
    u32 r13;

    args.r[0] = param_r4;
    args.r[1] = 0x70000008u;
    r13 = tc_call(0x8c077ab2u, &args);
    if (r13 != 0u) {
        args.r[0] = r13;
        args.r[1] = 0u;
        tc_call(0x8c059440u, &args);
        args.r[0] = r13;
        tc_call(0x8c059604u, &args);
    }
}
