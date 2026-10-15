#include "tc_rt.h"

void fn_8c06359c(u32 param_r4)
{
    u32 r4 = param_r4;

    /* add #0x4,r4 ; fmov.s @r4,fr14 */
    r4 = r4 + 4;
    sh4_set_fr(14, rdf32(r4));

    /* add #0xc,r4 ; fmov.s @r4,fr13 */
    r4 = r4 + 12;
    sh4_set_fr(13, rdf32(r4));

    /* add #0xc,r4 ; rts ; fmov.s @r4,fr12 (delay slot) */
    r4 = r4 + 12;
    sh4_set_fr(12, rdf32(r4));
}
