#include "game.h"

/* Records attacker as the last entity to damage the player who controls unit.
 * Only a unit that is a player's and not halted takes it. */
void Unit_NotifyAttacker(Entity *unit, Entity *attacker)
{
    Player *player;

    if ((unit->state_flags & ENTITY_STATE_PLAYER) == 0) {
        return;
    }
    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return;
    }
    player = ENTITY_UNIT(unit)->player;
    if (player == NULL) {
        return;
    }
    player->attacker = attacker;
}
