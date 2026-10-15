#include "tc_rt.h"

s32 fn_8c016344(s32 param_1, s32 param_2)
{
    /* After the prologue r15 = 0x8cffdff0; local_c lives at r15+4. */
    u32 frame = 0x8cffdff0u;
    u32 local_c = frame + 4u;
    TcArgs args = {{0}};
    u32 r0;
    u32 r2;

    wr32(local_c, (u32)param_1);
    wr32(frame, (u32)param_2);

    args.r[0] = (u32)param_1;
    r0 = tc_call(0x8c068320u, &args);

    r2 = (u32)param_1 + r0 + 1u;
    wr32(local_c, r2);

    if (param_2 == 2) {
        args.r[0] = local_c;
        tc_call(0x8c01c0e8u, &args);
    } else if (param_2 == 1 || param_2 == 3 || param_2 == 4 || param_2 == 5) {
        args.r[0] = local_c;
        tc_call(0x8c01ca2cu, &args);
    }

    return (s32)rd32(local_c);
}
