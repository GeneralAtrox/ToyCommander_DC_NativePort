#include "game.h"

f32 Ramp_Update(RampedValue *ramp)
{
    u32 n1, n2;

    if (ramp->value != ramp->target) {
        n1 = g_gameTime;
        n2 = n1 - ramp->start_time;
        if (n2 != 0) {
            ramp->start_time = n1;
            ramp->value = sh4_fmac(ramp->rate, (f32)(s32)n2, ramp->value);
            if (ramp->rate > 0.0f) {
                if (!(ramp->value > ramp->target)) {
                    return ramp->value;
                }
                ramp->value = ramp->target;
            } else if (ramp->target > ramp->value) {
                ramp->value = ramp->target;
            }
        }
    }
    return ramp->value;
}
