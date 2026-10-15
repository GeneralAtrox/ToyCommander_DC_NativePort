#include "game.h"

/* Rumbles the pad of a player's unit while its bonus time runs, for at most RUMBLE_BONUS_MAX_TICKS. Nothing
 * happens during a game mode other than 0, for a unit that is not a halted player's, or with no_rumble set. */
void Unit_RumbleBonusTime(Entity *unit, s32 ticks)
{
    UnitExt *ext;
    Player *player;
    s32 duration;

    if (g_gameMode != 0) {
        return;
    }
    if ((unit->state_flags & ENTITY_STATE_HALTED_A) == 0) {
        return;
    }
    if ((unit->state_flags & ENTITY_STATE_PLAYER) == 0) {
        return;
    }
    ext = ENTITY_UNIT(unit);
    if (ext->no_rumble != 0) {
        return;
    }
    player = ext->player;

    duration = ticks;
    if (duration > RUMBLE_BONUS_MAX_TICKS) {
        duration = RUMBLE_BONUS_MAX_TICKS;
    }
    Rumble_Start(player->port, 5, 0x32, (u32)duration, 0);
}
