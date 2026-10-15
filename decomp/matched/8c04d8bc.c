#include "tc_rt.h"

u32 fn_8c04d8bc(u32 param_1, s32 param_2)
{
    u32 r13 = param_1;
    s32 r12 = param_2;
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    s32 limit = 256;

    if (r13 == 0) {
        r13 = 0x8c0df504;
        if (r12 >= limit) {
            r12 = limit;
        }
    }

    args.r[0] = r13;
    args.r[1] = 0x8c0df938;
    args.r[2] = (u32)r12;
    (void)tc_call(0x8c068370, &args);

    return r13;
}
