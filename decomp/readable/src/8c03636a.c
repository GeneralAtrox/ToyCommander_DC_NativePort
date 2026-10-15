#include "game.h"

/* Sets a kind-11 unit's thrust from its throttle ramp, then updates its bonus time. */
void Unit_DriveK11(Entity *e)
{
    UnitExt *unit = ENTITY_UNIT(e);
    UnitBodyK11 *body = (UnitBodyK11 *)e->body;
    f32 throttle;
    u32 flags;
    s32 boost;

    throttle = Ramp_Update(&unit->throttle);
    flags = e->state_flags;
    boost = (s32)(flags & ENTITY_STATE_BONUS_TIME);

    if ((flags & 0x20000u) == 0) {
        Body_SetK11Thrust(body, boost, throttle);
    } else {
        Body_SetK11ThrustLanded(body, boost, throttle);
    }

    Unit_UpdateBonusTime(e);
}
