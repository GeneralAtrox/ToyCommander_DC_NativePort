#include "tc_rt.h"

u32 fn_8c0562c0(s32 param_1, u32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0}, {0}};
    u32 r0;

    /* The original saves both parameters in its frame below r15 = 0x8cffe000 before branching. */
    wr32(0x8cffdff8, (u32)param_1);
    wr32(0x8cffdff4, param_2);

    if (param_1 == -2) {
        return rd32(0x8c0fc3a4);
    }
    if (param_1 == -1) {
        return 0;
    }

    args.r[0] = rd32(param_2);
    args.r[1] = rd32(param_2 + 4);
    args.r[2] = (u32)param_1;
    r0 = tc_call(0x8c04f71c, &args);

    args.r[0] = r0;
    args.r[1] = 0;
    return tc_call(0x8c05650e, &args);
}
