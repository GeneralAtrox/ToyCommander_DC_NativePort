#include "tc_rt.h"

f32 fn_8c05d5c4(u32 param_r4)
{
    TcArgs args = { { 0 }, { 0 } };
    f32 r;

    args.r[0] = param_r4;
    r = tc_callf(0x8c0612e4u, &args);
    return sh4_fsrra(r);
}
