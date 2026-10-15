#include "game.h"

/* Adds what MeterAnim_Take hands out to m->value. Once value reaches target (in the
 * direction of rate) it stops at target and clears rate. Returns the new value. */
s32 MeterAnim_Step(MeterAnim *m)
{
    s32 taken;
    s32 value;
    s32 reached;

    taken = MeterAnim_Take(m);
    value = m->value;
    if (taken == 0) {
        return value;
    }

    value = (s32)((u32)value + (u32)taken);
    if (m->rate > 0) {
        reached = (value >= m->target);
    } else {
        reached = (value <= m->target);
    }
    if (reached) {
        m->rate = 0;
        value = m->target;
    }
    m->value = value;
    return value;
}
