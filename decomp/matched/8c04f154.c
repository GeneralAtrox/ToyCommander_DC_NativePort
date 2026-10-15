#include "tc_rt.h"

f32 fn_8c04f154(f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    f32 fr5 = param_fr5;

    /* fldi0 fr3; fcmp/gt fr3,fr6: T = (fr6 > 0.0f); bf branches when T is clear */
    if (!(param_fr6 > 0.0f)) {
        return param_fr4;
    }

    fr5 = fr5 - param_fr4;   /* fsub fr4,fr5 */
    fr5 = fr5 * param_fr7;   /* fmul fr7,fr5 */
    fr5 = fr5 / param_fr6;   /* fdiv fr6,fr5 */
    fr5 = fr5 + param_fr4;   /* fadd fr4,fr5 */
    return fr5;              /* fmov fr5,fr0 in rts delay slot */
}
