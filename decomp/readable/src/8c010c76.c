#include "game.h"

/* Unit_RumbleBonusTime takes four integer arguments (r4..r7); game.h declares only the first two. */
static void Unit_NotifyBonusTime(Entity *unit, s32 ticks, UnitExt *ext, u32 timeSource)
{
    void (*callee)(u32, u32, u32, u32) = (void (*)(u32, u32, u32, u32))Unit_RumbleBonusTime;

    callee((u32)(uintptr_t)unit, (u32)ticks, (u32)(uintptr_t)ext, timeSource);
}

/* Adds ticks to the unit's bonus time. A unit with no bonus time running starts one from the current game time.
 * Returns 0 and changes nothing if the unit is halted. */
s32 Unit_AddBonusTime(Entity *unit, s32 ticks)
{
    u32 flags = unit->state_flags;
    UnitExt *ext;
    u32 timeSource;
    u32 bonusEnd;

    if ((flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }
    ext = ENTITY_UNIT(unit);
    if ((flags & ENTITY_STATE_BONUS_TIME) != 0) {
        timeSource = ENTITY_STATE_BONUS_TIME;
        bonusEnd = ext->bonus_end + (u32)ticks;
    } else {
        unit->state_flags = flags | ENTITY_STATE_BONUS_TIME;
        timeSource = (u32)(uintptr_t)&g_gameTime;
        ext->bonus_start = g_gameTime;
        bonusEnd = g_gameTime + (u32)ticks;
    }
    ext->bonus_end = bonusEnd;
    Unit_NotifyBonusTime(unit, ticks, ext, timeSource);
    return 1;
}
