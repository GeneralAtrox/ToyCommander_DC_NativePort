#include "tc_rt.h"

f32 fn_8c0611c0(u32 param_r4)
{
    f32 sin_out;
    f32 cos_out;

    /* lds r4,FPUL ; rts ; _fsca FPUL,dr0 : sin -> fr0, cos -> fr1 */
    sh4_fsca(param_r4, &sin_out, &cos_out);
    (void)cos_out;
    return sin_out;
}
