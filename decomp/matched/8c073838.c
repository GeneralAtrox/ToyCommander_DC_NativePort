#include "tc_rt.h"

s32 fn_8c073838(s32 param_1, u32 param_2)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 r13;

    /* frame spills of the two arguments: @(4,r15) = param_1, @r15 = param_2 (r15 = 0x8cffdff0 here) */
    wr32(0x8cffdff4u, (u32)param_1);
    wr32(0x8cffdff0u, param_2);

    a.r[0] = 0x34u;
    r13 = tc_call(0x8c04f0ccu, &a);
    if (r13 != 0u) {
        if ((u32)param_1 != 0u) {
            a.r[0] = r13;
            a.r[1] = (u32)param_1;
            a.r[2] = 0x34u;
            (void)tc_call(0x8c04efa8u, &a);
        } else {
            a.r[0] = r13;
            a.r[1] = 0x34u;
            (void)tc_call(0x8c04eed8u, &a);
        }
        if (param_2 != 0u) {
            wr32(param_2, 0x34u);
        }
    }
    return (s32)r13;
}
