#include "tc_rt.h"

f32 fn_8c06375c(s32 param_r4)
{
    TcArgs args = { { (u32)param_r4, 0, 0, 0 }, { 0 }, { (u32)param_r4, 0, 0, 0, 0, 0, 0, 0 } };
    f32 fr3;
    f32 fr4;
    u32 r2;

    fr3 = tc_callf(0x8c0612e4u, &args);
    r2 = (u32)param_r4;
    fr4 = rdf32(r2 + 0xcu);
    fr3 = fr4 * fr4 + fr3;
    return fr3;
}
