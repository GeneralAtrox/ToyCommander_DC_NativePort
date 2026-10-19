#include "tc_rt.h"

f32 fn_8c0611c8(u32 param_1)
{
    f32 sin_out;
    f32 cos_out;

    /* lds r4,FPUL; fsca FPUL,dr0: sin -> fr0, cos -> fr1 (front bank, no xf effect).
     * The delay slot fmov fr1,fr0 then copies cos into fr0, which is the return value in fr0. */
    sh4_fsca(param_1, &sin_out, &cos_out);
    (void)sin_out;
    return cos_out;
}
