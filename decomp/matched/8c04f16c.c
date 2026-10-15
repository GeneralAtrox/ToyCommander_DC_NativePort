#include "tc_rt.h"

f32 fn_8c04f16c(f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    f32 fr3 = 0.0f;
    f32 fr5 = param_fr5;

    /* fldi0 fr3; fcmp/gt fr3,fr6; bf LAB_186 */
    if (!(param_fr6 > fr3)) {
        return param_fr4;
    }
    /* fcmp/gt fr3,fr7; bf LAB_186 */
    if (!(param_fr7 > fr3)) {
        return param_fr4;
    }
    /* fcmp/gt fr7,fr6; bf LAB_182 */
    if (!(param_fr6 > param_fr7)) {
        return fr5;
    }
    /* LAB_17a: fsub fr4,fr5; fmul fr7,fr5; fdiv fr6,fr5; fadd fr4,fr5 */
    fr5 = fr5 - param_fr4;
    fr5 = fr5 * param_fr7;
    fr5 = fr5 / param_fr6;
    fr5 = fr5 + param_fr4;
    /* LAB_182: fmov fr5,fr0; rts */
    return fr5;
}
