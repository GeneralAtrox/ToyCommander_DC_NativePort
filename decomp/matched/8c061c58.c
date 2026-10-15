#include "tc_rt.h"

void fn_8c061c58(u32 param_r4)
{
    /* fmov.s @r4+,fr2 ; fneg fr2 */
    sh4_set_fr(2, rdf32(param_r4));
    sh4_set_fr(2, -sh4_fr(2));
    /* fmov.s @r4+,fr1 ; fneg fr1 */
    sh4_set_fr(1, rdf32(param_r4 + 4));
    sh4_set_fr(1, -sh4_fr(1));
    /* fmov.s @r4,fr0 ; _fneg fr0 */
    sh4_set_fr(0, rdf32(param_r4 + 8));
    sh4_set_fr(0, -sh4_fr(0));
    /* shared tail at 8c061bf2 */
    sh4_set_fr(3, 1.0f);             /* fldi1 fr3 */
    sh4_ftrv_fv(0);                  /* ftrv xmtrx,fv0 */
    sh4_fschg();                     /* fschg */
    sh4_set_xf(12, sh4_fr(0));       /* fmov fr0,fr13 */
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));       /* fmov fr2,fr15 */
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();                     /* _fschg (delay slot of rts) */
}
