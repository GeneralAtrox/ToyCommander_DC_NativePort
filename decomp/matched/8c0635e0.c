#include "tc_rt.h"

void fn_8c0635e0(f32 param_fr4)
{
    sh4_set_fr(13, sh4_fr(13) * param_fr4);
    sh4_set_fr(14, sh4_fr(14) * param_fr4);
    sh4_set_fr(12, sh4_fr(12) * param_fr4);
}
