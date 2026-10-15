#include "tc_rt.h"

void fn_8c05101e(u32 param_r4, u32 param_r5, f32 param_fr4)
{
    u32 i;
    u32 base;

    /* Entry block: scale the vector at r5 (stores in order +8, +4, +0).
     * The original also spills fr4 and r5 to the stack frame; those spills
     * are only reloaded by the function itself and are not modelled. */
    wrf32(param_r5 + 8, rdf32(param_r5 + 8) * param_fr4);
    wrf32(param_r5 + 4, rdf32(param_r5 + 4) * param_fr4);
    wrf32(param_r5, rdf32(param_r5) * param_fr4);

    /* Loop: r4 iterations, vector i at r5 + 24 * (i + 1). */
    for (i = 0; i < param_r4; i++) {
        base = param_r5 + 24 * (i + 1);
        wrf32(base + 8, rdf32(base + 8) * param_fr4);
        wrf32(base + 4, rdf32(base + 4) * param_fr4);
        wrf32(base, rdf32(base) * param_fr4);
    }
}
