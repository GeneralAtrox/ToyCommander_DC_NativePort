#include "tc_rt.h"

u32 fn_8c01e97c(u32 param_1, u32 param_2)
{
    /* r15 after the prologue: the frame is below the entry value 0x8cffe000 */
    u32 sp = 0x8cffdfecu;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    s32 idx;
    u32 target;
    u32 ret;

    wr32(sp + 4, param_1);
    wr32(sp, param_2);

    do {
        args.r[0] = sp + 4;
        args.r[1] = param_2;
        ret = tc_call(0x8c01be88u, &args);

        idx = (s32)(s16)(u16)ret;
        target = rd32(0x8c0a57d4u + ((u32)idx << 2));

        args.r[0] = sp + 4;
        args.r[1] = rd32(sp);
        ret = tc_call(target, &args);
    } while (ret != 1);

    return 1;
}
