#include "tc_rt.h"

void fn_8c0349c2(f32 param_fr5)
{
    /* fmov fr5,fr0 (delay slot of rts) */
    sh4_set_fr(0, param_fr5);
}
