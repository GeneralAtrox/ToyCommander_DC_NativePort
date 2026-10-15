#include "tc_rt.h"

f32 fn_8c05ff2c(s32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7)
{
    TcArgs args = {0};
    u32 p1 = (u32)param_r4;

    if (rd32(p1 + 0x3c) == 0 || rd32(p1 + 0x34) == 0) {
        return rdf32(0x8c0a0ee4);
    }

    /* The original copies three words from *param_r6 to the outgoing stack
       args and pushes param_r7 as the fourth one. */
    args.s[0] = rd32(param_r6);
    args.s[1] = rd32(param_r6 + 0x4);
    args.s[2] = rd32(param_r6 + 0x8);
    args.s[3] = param_r7;

    args.r[0] = p1;
    args.r[1] = rd32(p1 + 0x3c);
    args.r[2] = rd32(rd32(p1 + 0x34) + 0x38);
    args.r[3] = param_r5;
    return tc_callf(0x8c05fe5c, &args);
}
