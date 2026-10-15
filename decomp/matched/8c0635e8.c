#include "tc_rt.h"

void fn_8c0635e8(u32 param_r4)
{
    u32 p = param_r4;
    f32 fr3;

    fr3 = rdf32(p);
    p += 4;
    sh4_set_fr(14, sh4_fr(14) + fr3);
    fr3 = rdf32(p);
    p += 4;
    sh4_set_fr(13, sh4_fr(13) + fr3);
    fr3 = rdf32(p);
    sh4_set_fr(12, sh4_fr(12) + fr3);
}
