#include "tc_rt.h"

/* FAIL fixture: fr14 gets 0 instead of the fr4 input. */
void fn_8c063578(f32 param_fr4)
{
    sh4_set_fr(13, param_fr4);
    sh4_set_fr(12, param_fr4);
    sh4_set_fr(14, 0.0f);
}
