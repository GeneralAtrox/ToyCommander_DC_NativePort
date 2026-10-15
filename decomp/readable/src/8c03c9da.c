#include "game.h"

/* Sets the thrust of a landed K11 body. A boost copies the boost thrust; otherwise the thrust is the
 * low thrust scaled by the throttle, reached over the first quarter of the throttle range. */
static f32 *Body_K11ThrustField(UnitBodyK11 *body)
{
    return (f32 *)((u8 *)body + 0x140);
}

void Body_SetK11ThrustLanded(UnitBodyK11 *body, s32 boost, f32 throttle)
{
    f32 *thrust = Body_K11ThrustField(body);
    f32 total = 0.25f;
    f32 elapsed = throttle;

    if (boost != 0) {
        *thrust = BODY_K11_THRUST_BOOST(body);
        return;
    }

    if (!(total > throttle)) {
        elapsed = total;
    }

    *thrust = Math_LerpProgress(0.0f, BODY_K11_THRUST_LOW(body), total, elapsed);
}
