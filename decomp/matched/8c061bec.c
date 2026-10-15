#include "tc_rt.h"

void fn_8c061bec(u32 param_r4)
{
    sh4_set_fr(2, rdf32(param_r4));
    sh4_set_fr(1, rdf32(param_r4 + 4));
    sh4_set_fr(0, rdf32(param_r4 + 8));
    sh4_set_fr(3, 1.0f);
    sh4_ftrv_fv(0);
    sh4_fschg();
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();
}
