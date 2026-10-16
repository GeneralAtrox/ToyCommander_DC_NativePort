#include "tc_rt.h"

/* Original: fmov fr4,fr13; fmov fr4,fr12; rts; fmov fr4,fr14 (delay slot).
 * fr4 is read before anything writes it: a float input found by dataflow (the decompiler showed void). */
void fn_8c063578(f32 param_fr4)
{
    sh4_set_fr(13, param_fr4);
    sh4_set_fr(12, param_fr4);
    sh4_set_fr(14, param_fr4);
}
