#include "tc_rt.h"

u32 fn_8c04aefa(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    s32 i;
    u32 addr;
    u32 ret;
    TcArgs args = {{0}, {0}};

    i = 0;
    if ((s32)rd32(param_1) > 0) {
        do {
            addr = rd32(param_1 + 8) + (u32)i * 140u + 4u;
            args.r[0] = rd32(addr);
            args.r[1] = param_3;
            ret = tc_call(param_2, &args);
            wr32(addr, ret);
            if (ret == 0) {
                if (param_4 != 0) {
                    args.r[0] = (u32)i;
                    args.r[1] = param_1;
                    tc_call(param_4, &args);
                }
                return 0;
            }
            i = i + 1;
        } while (i < (s32)rd32(param_1));
    }
    args.r[0] = param_1;
    tc_call(0x8c04af62u, &args);
    return 1;
}
