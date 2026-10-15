#include "game.h"

/* Steps a kind-10 unit's throttle ramp, then drives its body with the throttle, brake and bonus-time boost. */
void Unit_DriveK10(Entity *e)
{
    UnitExt *unit = ENTITY_UNIT(e);
    UnitBodyK10 *body = (UnitBodyK10 *)e->body;
    f32 throttle;
    s32 brake;
    s32 boost;

    throttle = Ramp_Update(&unit->throttle);
    boost = (s32)(e->state_flags & ENTITY_STATE_BONUS_TIME);
    /* Kind 10 has no named field here: the word at UnitExt + 0x2c0 (in unknown_2b4). */
    brake = *(s32 *)((u8 *)unit + 0x2c0);
    Body_SetK10Drive(body, brake, boost, throttle);
    Unit_UpdateBonusTime(e);
}
