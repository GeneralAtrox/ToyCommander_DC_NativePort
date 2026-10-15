#include "game.h"

/* Rumbles the pad of the player who controls the unit when it takes damage.
 * A hit of 500 or more rumbles harder and longer. */
void Unit_RumbleOnDamage(Entity *unit, s32 damage)
{
    UnitExt *ext;
    Player *player;
    u32 strength;
    u32 pulse;
    u32 duration;

    if (g_gameMode != 0) {
        return;
    }
    if ((unit->state_flags & ENTITY_STATE_PLAYER) == 0) {
        return;
    }

    ext = ENTITY_UNIT(unit);
    player = ext->player;
    if (ext->no_rumble != 0) {
        return;
    }

    if (damage >= 500) {
        strength = 3;
        pulse = 30;
        duration = 500;
    } else {
        strength = 1;
        pulse = 20;
        duration = 150;
    }

    /* The original also passes 8 as the fifth argument, on the stack. */
    Rumble_Start(player->port, strength, pulse, duration, 8);
}
