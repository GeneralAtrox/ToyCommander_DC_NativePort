#include "tc_rt.h"

u32 fn_8c04ed54(u32 param_1, s32 param_2, u32 param_r4)
{
    TcArgs args = {{param_r4, 1, 0, 0}};
    u32 first;
    u32 second;
    u32 global;

    second = 0;
    first = tc_call(0x8c04cf18, &args);
    if (first != 0) {
        args.r[0] = first;
        args.r[1] = param_1;
        args.r[2] = (u32)param_2;
        args.r[3] = 0;
        second = tc_call(0x8c04d04c, &args);
        global = rd32(0x8c0a7588);
        if (global != 0) {
            args.r[0] = first;
            args.r[1] = 0;
            args.r[2] = 0;
            args.r[3] = 0;
            tc_call(0x8c04e50e, &args);
            wr32(0x8c0a7588, 0);
        } else {
            args.r[0] = first;
            args.r[1] = 0;
            args.r[2] = 0;
            args.r[3] = 0;
            if (rd32(0x8c0a758c) != 0) {
                tc_call(0x8c04d9de, &args);
            } else {
                tc_call(0x8c04f854, &args);
            }
        }
    }
    return (second == (u32)param_2) ? 1u : 0u;
}
