#include "tc_rt.h"

/* Original: fmov.s @r4,fr14; add #0xc,r4; fmov.s @r4,fr13; add #0xc,r4; rts; fmov.s @r4,fr12.
 * Three float loads from r4, r4+12 and r4+24 into fr14, fr13 and fr12. No calls, no stores. */
void fn_8c063590(u32 param_r4)
{
    sh4_set_fr(14, rdf32(param_r4));
    sh4_set_fr(13, rdf32(param_r4 + 12));
    sh4_set_fr(12, rdf32(param_r4 + 24));
}
