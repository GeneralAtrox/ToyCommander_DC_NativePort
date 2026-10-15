#include "tc_rt.h"

u32 fn_8c05dbc2(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 kind;
    u32 r;

    args.r[0] = param_1;
    args.r[1] = param_2;
    args.r[2] = param_3 + 4;

    r = tc_call(0x8c05d9f4, &args);
    if (r == 0) {
        return 0;
    }

    kind = rd8(param_3);
    if (kind == 0) {
        return tc_call(0x8c05da54, &args);
    }
    if (kind == 1) {
        return 1;
    }
    if (kind == 2) {
        return tc_call(0x8c05db36, &args);
    }
    return tc_call(0x8c05db96, &args);
}
