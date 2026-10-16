#include "tc_rt.h"

/* FAIL fixture: the fsqrt in the delay slot of rts is dropped (the callee's fr0 is returned as is). */
f32 fn_8c042384(u32 param_r4)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    f32 fr0;

    args.r[0] = param_r4;
    fr0 = tc_callf(0x8c0612e4u, &args);
    return fr0;
}
