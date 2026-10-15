#include "tc_rt.h"

s32 fn_8c04126c(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {0};
    s16 sel;
    u32 r13;
    u32 ret;

    sel = (s16)rd16(param_2 + 8);
    if (sel == 0) {
        r13 = rd32(param_2);
    } else {
        if (sel != 1 && sel != 2) {
            return 0;
        }
        r13 = rd32(param_2 + 4);
    }

    /* r4 = *param_1 (delay slot of the jsr), r5 = param_3, r6 = r13 */
    args.r[0] = rd32(param_1);
    args.r[1] = param_3;
    args.r[2] = r13;
    ret = tc_call(0x8c04cfac, &args);
    if (ret != r13) {
        return 0;
    }
    return (s32)r13;
}
