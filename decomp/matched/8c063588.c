#include "tc_rt.h"

void fn_8c063588(u32 param_r4)
{
    /* fmov.s @r4+,fr14 ; fmov.s @r4+,fr13 ; rts ; _fmov.s @r4,fr12
     * r4 is advanced by 4 after each of the first two loads, so fr12 reads @(r4+8). */
    sh4_set_fr(14, rdf32(param_r4));
    sh4_set_fr(13, rdf32(param_r4 + 4));
    sh4_set_fr(12, rdf32(param_r4 + 8));
}
