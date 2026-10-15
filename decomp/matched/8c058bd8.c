#include "tc_rt.h"

u32 fn_8c058bd8(s32 param_1, u32 param_2)
{
    TcArgs args = {{(u32)param_1, param_2, 0, 0}, {0}};
    u32 base = (u32)param_1;
    u32 ret = 0;
    u32 r0;

    if (rd32(base + 0x20) == 0) {
        do {
            r0 = tc_call(0x8c04bfe0, &args);
        } while (r0 != 0);
        args.r[0] = param_2;
        args.r[1] = base + 8;
        r0 = tc_call(0x8c06d028, &args);
        if (r0 == 0) {
            do {
                r0 = tc_call(0x8c04bfe0, &args);
            } while (r0 != 0);
            ret = 1;
        }
    }
    return ret;
}
