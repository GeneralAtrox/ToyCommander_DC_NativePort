#include "tc_rt.h"

f32 fn_8c011686(u32 param_r4, u32 param_r5)
{
    TcArgs args = {0};
    f32 fr0;

    /* sts.l PR,@-r15: PR is not readable here, so the saved value is a placeholder */
    wr32(0x8cffe000 - 4, 0);

    args.r[0] = param_r4;
    args.r[1] = param_r5;
    fr0 = tc_callf(0x8c061378, &args);

    /* lds.l @r15+,PR restores PR (no memory change); fsqrt fr0 runs in the rts delay slot */
    return sh4_fsqrt_rm(fr0);
}
