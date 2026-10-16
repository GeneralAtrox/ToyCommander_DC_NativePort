#include "tc_rt.h"

/* fsqrt of the callee's fr0 under FPSCR.DN=1: a denormal input counts as zero, so its square root is zero. */
f32 fn_8c011686(u32 param_r4, u32 param_r5)
{
    TcArgs args = { { 0 } };

    args.r[0] = param_r4;
    args.r[1] = param_r5;
    return sh4_fsqrt_rm(tc_callf(0x8c061378u, &args));
}
