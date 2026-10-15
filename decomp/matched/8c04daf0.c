#include "tc_rt.h"

u32 fn_8c04daf0(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args;
    u32 saved_r5;
    u32 glob;
    u32 r0;
    u32 count;

    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    saved_r5 = param_2;

    if (param_3 == 0) {
        return 0;
    }

    if (param_3 >= 2048) {
        args.r[0] = param_1;
        args.r[1] = param_3 >> 11;
        args.r[2] = saved_r5;
        r0 = tc_call(0x8c0b2a98, &args);
        if (r0 != 0) {
            return 0;
        }
        return (param_3 >> 11) << 11;
    }

    glob = rd32(0x8c0df82c);
    args.r[0] = param_1;
    args.r[1] = 1;
    args.r[2] = glob;
    r0 = tc_call(0x8c0b2932, &args);
    if (r0 != 0) {
        return param_3;
    }

    args.r[0] = param_1;
    do {
        count = tc_call(0x8c0b2d0c, &args);
    } while (count == 1);

    glob = rd32(0x8c0df82c);
    args.r[0] = saved_r5;
    args.r[1] = glob;
    args.r[2] = param_3;
    (void)tc_call(0x8c04efa8, &args);

    wr32(0x8c0a7594, 2048);
    return param_3;
}
