#include "game.h"

/* Gives the player's pad a short rumble when a halted player unit is tapped (unless rumble is disabled). */
void Unit_RumbleTap(Entity *unit)
{
    UnitExt *ext;
    Player *player;

    if (g_gameMode != 0) {
        return;
    }
    if ((unit->state_flags & ENTITY_STATE_HALTED_A) == 0) {
        return;
    }
    if ((unit->state_flags & ENTITY_STATE_PLAYER) == 0) {
        return;
    }
    ext = unit->ext.unit;
    if (ext->no_rumble != 0) {
        return;
    }
    player = ext->player;
    Rumble_Start(player->port, 1, 0x28, 150, 0);
}
