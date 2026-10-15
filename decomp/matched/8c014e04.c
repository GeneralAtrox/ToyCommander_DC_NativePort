#include "tc_rt.h"

void fn_8c014e04(f32 param_fr4)
{
    f32 fr4 = param_fr4;
    f32 fr3;

    /* fldi1 fr5; fcmp/gt fr4,fr5 (T = 1.0 > fr4); bf: skip when T == 0 */
    if (1.0f > fr4) {
        fr4 = 1.0f;
    }

    /* mova 0x8c014e64,r0; fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c014e64);

    /* mov.l 0x8c014e68,r3 (= 0x8c0a77f4); fmul fr3,fr4 */
    fr4 = fr4 * fr3;

    /* rts; _fmov.s fr4,@r3 (delay slot, executes before rts) */
    wrf32(0x8c0a77f4, fr4);
}
