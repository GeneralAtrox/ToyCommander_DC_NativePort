#include "game.h"

/* Drives a K10 unit: advances its throttle ramp, passes the braking and bonus-time state to the body's drive
 * inputs, then updates the bonus time. */
void Unit_DriveK10(Entity *e)
{
    UnitBodyK10 *body = ENTITY_BODY_K10(e);
    UnitExt *unit = ENTITY_UNIT(e);
    f32 throttle;
    s32 brake;
    s32 boost;

    throttle = Ramp_Update(&unit->throttle);
    brake = (s32)UNIT_K10_BRAKING(unit);
    boost = (s32)(e->state_flags & ENTITY_STATE_BONUS_TIME);
    Body_SetK10Drive(body, brake, boost, throttle);
    Unit_UpdateBonusTime(e);
}
