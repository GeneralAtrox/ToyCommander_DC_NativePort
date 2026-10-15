#include "tc_rt.h"

void fn_8c061498(u32 param_r4)
{
    u32 r4 = param_r4;

    sh4_frchg();
    sh4_set_fr(10, rdf32(r4));
    r4 += 4;
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(6, rdf32(r4));
    r4 += 4;
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(2, rdf32(r4));
    r4 += 4;
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(9, rdf32(r4));
    r4 += 4;
    sh4_set_fr(15, 1.0f);
    sh4_set_fr(5, rdf32(r4));
    r4 += 4;
    sh4_set_fr(1, rdf32(r4));
    r4 += 4;
    sh4_set_fr(8, rdf32(r4));
    r4 += 4;
    sh4_set_fr(4, rdf32(r4));
    r4 += 4;
    sh4_set_fr(0, rdf32(r4));
    r4 += 4;
    sh4_set_fr(14, rdf32(r4));
    r4 += 4;
    sh4_set_fr(13, rdf32(r4));
    r4 += 4;
    sh4_set_fr(12, rdf32(r4));
    sh4_frchg();
}
