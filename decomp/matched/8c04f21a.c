#include "tc_rt.h"

u32 fn_8c04f21a(u32 param_1)
{
    TcArgs args = {0};
    u32 r4;
    u32 r0;

    args.r[0] = param_1;
    tc_call(0x8c04f42e, &args);

    args.r[0] = param_1;
    r4 = tc_call(0x8c04f198, &args);
    if (r4 == 0) {
        return 1;
    }
    if (param_1 == 0 || rd32(0x8c0dfc70) == 0) {
        return 0;
    }

    args.r[0] = r4;
    r0 = tc_call(param_1, &args);
    if (r0 != 1) {
        return 0;
    }
    return 1;
}
