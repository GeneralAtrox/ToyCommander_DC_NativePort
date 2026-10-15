#include "game.h"

/* Sets limits->first from the two values, then (when from != to) the min/max range.
 * The angles are sorted, negated and wrapped to 16 bits; min is signed, max is unsigned. */
void AngleLimits_SetFirst(AngleLimits *limits, s32 value_a, s32 value_b, s32 from, s32 to, s32 value_c)
{
    AngleLimit *first = &limits->first;
    s32 min_angle = from;
    s32 max_angle = to;

    if (value_a == -1) {
        return;
    }

    limits->flags |= ANGLE_LIMIT_FIRST_SET;
    first->value_a = value_a;
    first->value_b = value_b;
    first->value_c = value_c;
    if (from == to) {
        return;
    }

    Math_SwapS32(&min_angle, &max_angle);
    min_angle = (s32)((0u - (u32)min_angle) & 0xffffu);
    max_angle = (s32)((0u - (u32)max_angle) & 0xffffu);
    if (min_angle > 0x8000) {
        min_angle -= 0x10000;
    }

    limits->flags |= ANGLE_LIMIT_FIRST_RANGE;
    first->min = min_angle;
    first->max = max_angle;
}
