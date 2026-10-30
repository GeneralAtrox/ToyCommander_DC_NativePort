#include "game.h"

/* Runs a unit's bonus time: keeps its engine effects going until the bonus ends, then clears the bonus. */
void Unit_UpdateBonusTime(Entity *e)
{
    UnitExt *unit;
    u32 unit_addr;
    u32 spare_arg_6;
    u32 spare_arg_7;

    spare_arg_6 = sh4_r(6);
    spare_arg_7 = sh4_r(7);
    if ((e->state_flags & ENTITY_STATE_BONUS_TIME) == 0) {
        return;
    }
    unit = ENTITY_UNIT(e);
    unit_addr = (u32)(uintptr_t)unit;
    if (g_gameTime < unit->bonus_end) {
        sh4_set_r(5, unit_addr);
        Unit_UpdateEngineFx(e);
        /* The callee leaves r6 and r7 advanced by what it did; it does not write r5, which still holds the unit. */
        sh4_set_r(5, unit_addr);
        sh4_set_r(6, spare_arg_6 + sh4_r(6));
        sh4_set_r(7, spare_arg_7 + sh4_r(7));
        return;
    }
    e->state_flags &= ~ENTITY_STATE_BONUS_TIME;
    unit->bonus_start = 0;
    unit->bonus_end = 0;
    sh4_set_r(5, unit_addr);
    sh4_set_r(6, 0);
    Unit_StopEngineSound(e);
    sh4_set_r(5, unit_addr + sh4_r(5));
    sh4_set_r(7, spare_arg_7 + sh4_r(7));
}
