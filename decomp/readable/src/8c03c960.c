#include "game.h"

/* Sets the K11 thrust. A boost (bonus time) gives the boost thrust; otherwise the thrust is the low-to-high
 * range of the body, progressed by the throttle above 0.25. */
void Body_SetK11Thrust(UnitBodyK11 *body, s32 boost, f32 throttle)
{
    f32 *thrust = (f32 *)((u8 *)body + 0x140);

    if (boost != 0) {
        *thrust = BODY_K11_THRUST_BOOST(body);
        return;
    }

    if (!(throttle < 0.25f)) {
        throttle = throttle - 0.25f;
    }

    *thrust = Math_LerpProgress(BODY_K11_THRUST_LOW(body), BODY_K11_THRUST_HIGH(body), 0.75f, throttle);
}
