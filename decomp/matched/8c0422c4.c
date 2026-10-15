#include "tc_rt.h"

s32 fn_8c0422c4(f32 param_fr4)
{
    TcArgs args = {0};
    f32 fr0;
    f32 fr2;
    f32 fr3;

    /* sts.l PR,@-r15 is not modelled: the runtime exposes no stack or PR access. */

    /* jsr @r3 (r3 = 0x8c067f90), fr4 passed through unchanged. */
    args.fr[0] = param_fr4;
    fr0 = tc_callf(0x8c067f90u, &args);

    /* fmov fr0,fr2 */
    fr2 = fr0;
    /* fmov.s @r0,fr3 with r0 = mova 0x8c0425b4 */
    fr3 = rdf32(0x8c0425b4u);
    /* fmul fr3,fr2 : fr2 = fr2 * fr3 */
    fr2 = fr2 * fr3;
    /* ftrc fr2,FPUL ; sts FPUL,r0 */
    return sh4_ftrc(fr2);
}
