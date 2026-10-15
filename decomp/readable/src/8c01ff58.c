#include "game.h"

/* Sets the second limit. value_a == -1 means no change. from and to are 16-bit angles; from is stored as a
 * signed value (0x8001..0xffff become negative), to is stored as is. A from equal to to leaves the range unset. */
void AngleLimits_SetSecond(AngleLimits *limits, s32 value_a, s32 value_b, s32 from, s32 to, s32 value_c)
{
    s32 min_angle;
    s32 max_angle;

    if (value_a == -1) {
        return;
    }

    limits->flags |= ANGLE_LIMIT_SECOND_SET;
    limits->second.value_a = value_a;
    limits->second.value_b = value_b;
    limits->second.value_c = value_c;

    if (from == to) {
        return;
    }

    min_angle = from & 0xffff;
    max_angle = to & 0xffff;
    if (min_angle > 0x8000) {
        min_angle -= 0x10000;
    }

    limits->flags |= ANGLE_LIMIT_SECOND_RANGE;
    limits->second.min = min_angle;
    limits->second.max = max_angle;
}
