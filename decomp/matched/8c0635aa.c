#include "tc_rt.h"

void fn_8c0635aa(u32 param_r4)
{
    /* The original only loads three floats from r4-relative addresses and
     * stores them into fr14, fr13 and fr12. It never writes memory, makes no
     * calls and does not touch xf0-xf15. */
    u32 r4 = param_r4;

    r4 = r4 + 0x8;
    sh4_set_fr(14, rdf32(r4));
    r4 = r4 + 0xc;
    sh4_set_fr(13, rdf32(r4));
    r4 = r4 + 0xc;
    sh4_set_fr(12, rdf32(r4));
}
