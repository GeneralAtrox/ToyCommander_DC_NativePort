#include "tc_rt.h"

f32 fn_8c04ad6c(f32 param_fr4, u32 param_r4)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 r0;
    f32 one;

    args.r[0] = param_r4;
    r0 = tc_call(0x8c04acc0u, &args);
    if (r0 == 0xffffffffu) {
        one = 1.0f;
        return -one;
    }
    args.r[0] = r0;
    args.fr[0] = param_fr4;
    (void)tc_callf(0x8c04a7dcu, &args);
    return param_fr4;
}
