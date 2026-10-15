#include "tc_rt.h"

void fn_8c063628(u32 param_r4)
{
    u32 r4 = param_r4;
    f32 old_fr14 = sh4_fr(14);
    f32 old_fr13 = sh4_fr(13);
    f32 old_fr12 = sh4_fr(12);
    f32 new_fr14;
    f32 new_fr13;
    f32 new_fr12;

    new_fr14 = rdf32(r4);
    r4 += 4;
    sh4_set_fr(14, new_fr14 - old_fr14);

    new_fr13 = rdf32(r4);
    r4 += 4;
    sh4_set_fr(13, new_fr13 - old_fr13);

    new_fr12 = rdf32(r4);
    sh4_set_fr(12, new_fr12 - old_fr12);
}
