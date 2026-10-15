#include "game.h"

/* Runs a unit's bonus time: keeps its engine effects going until the bonus ends, then clears the bonus. */
void Unit_UpdateBonusTime(Entity *e)
{
    UnitExt *unit;

    if ((e->state_flags & ENTITY_STATE_BONUS_TIME) == 0) {
        return;
    }
    unit = ENTITY_UNIT(e);
    if (g_gameTime < unit->bonus_end) {
        Unit_UpdateEngineFx(e);
        return;
    }
    e->state_flags &= ~ENTITY_STATE_BONUS_TIME;
    unit->bonus_start = 0;
    unit->bonus_end = 0;
    Unit_StopEngineSound(e);
}
