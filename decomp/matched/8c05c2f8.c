#include "tc_rt.h"

u32 fn_8c05c2f8(u32 param_1, u32 param_r4, u32 param_r6)
{
    TcArgs args = {0};
    u32 result = param_1;
    u32 cmd = (u32)rd8(param_1);

    args.r[0] = param_r4;
    args.r[1] = param_1;
    args.r[2] = param_r6;

    if (cmd == 0) {
        result = tc_call(0x8c05bb64, &args);
    } else if (cmd == 1) {
        result = tc_call(0x8c05c09c, &args);
    } else if (cmd == 2) {
        result = tc_call(0x8c05bfbc, &args);
    } else if (cmd == 3) {
        result = tc_call(0x8c05c27c, &args);
    }
    return result;
}
