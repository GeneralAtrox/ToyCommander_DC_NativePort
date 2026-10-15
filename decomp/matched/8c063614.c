#include "tc_rt.h"

void fn_8c063614(f32 param_fr4, u32 param_r4)
{
    u32 p;
    f32 t3;
    f32 t2;
    f32 r14;
    f32 r13;
    f32 r12;

    p = param_r4;

    /* fmov.s @r4+,fr3 ; fmul fr4,fr3 ; fsub fr3,fr14 */
    t3 = rdf32(p);
    p = p + 4;
    t3 = t3 * param_fr4;
    r14 = sh4_fr(14) - t3;

    /* fmov.s @r4+,fr3 ; fmul fr4,fr3 */
    t3 = rdf32(p);
    p = p + 4;
    t3 = t3 * param_fr4;

    /* fmov.s @r4,fr2 ; fmul fr4,fr2 */
    t2 = rdf32(p);
    t2 = t2 * param_fr4;

    /* fsub fr3,fr13 ; (delay slot) fsub fr2,fr12 ; rts */
    r13 = sh4_fr(13) - t3;
    r12 = sh4_fr(12) - t2;

    sh4_set_fr(14, r14);
    sh4_set_fr(13, r13);
    sh4_set_fr(12, r12);
}
