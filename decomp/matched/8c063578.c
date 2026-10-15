#include "tc_rt.h"

void fn_8c063578(f32 param_fr4)
{
    /* fmov fr4,fr13; fmov fr4,fr12; rts (delay slot: fmov fr4,fr14).
     * fr12..fr14 take the value of fr4. No guest memory writes, no calls,
     * back bank xf0-xf15 untouched. */
    sh4_set_fr(13, param_fr4);
    sh4_set_fr(12, param_fr4);
    sh4_set_fr(14, param_fr4);
}
