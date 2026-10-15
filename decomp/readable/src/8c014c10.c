#include "game.h"

/* Sets the value a meter animation moves towards. Nothing changes when the target is already set and the
 * magnitude of the current rate equals rate. Otherwise the rate is set with a sign that points at the target. */
void MeterAnim_SetTarget(MeterAnim *m, s32 rate, s32 target)
{
    s32 signed_rate;

    if (target == m->target && Math_AbsInt(m->rate) == rate) {
        return;
    }
    signed_rate = rate;
    if (target < m->value) {
        signed_rate = (s32)(0u - (u32)rate);
    }
    MeterAnim_SetRate(m, signed_rate);
    m->target = target;
}
