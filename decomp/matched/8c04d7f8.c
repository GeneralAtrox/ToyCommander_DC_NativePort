#include "tc_rt.h"

u32 fn_8c04d7f8(u32 param_1)
{
    u32 r13;
    u32 r0;
    TcArgs args = {0};

    r13 = rd32(0x8c0df828);
    if (r13 == 0) {
        return 0;
    }
    for (;;) {
        args.r[0] = r13 + 8;
        args.r[1] = param_1;
        r0 = tc_call(0x8c04f7b0, &args);
        if (r0 == 0) {
            return rd32(r13 + 4);
        }
        r13 = rd32(r13);
        if (r13 == 0) {
            break;
        }
    }
    return 0;
}
