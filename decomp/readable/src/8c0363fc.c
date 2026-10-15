#include "game.h"

/* Per-frame drive update for a kind-12 unit: steps its throttle ramp, applies the drive to its body (boosted while
 * bonus time runs), then advances the bonus time. */
void Unit_DriveK12(Entity *e)
{
    UnitBodyK12 *body = (UnitBodyK12 *)e->body;
    UnitExt *unit = e->ext.unit;
    f32 throttle;
    s32 boost;

    throttle = Ramp_Update(&unit->throttle);
    boost = (s32)(e->state_flags & ENTITY_STATE_BONUS_TIME);
    Body_SetK12Drive(body, boost, throttle);
    Unit_UpdateBonusTime(e);
}
