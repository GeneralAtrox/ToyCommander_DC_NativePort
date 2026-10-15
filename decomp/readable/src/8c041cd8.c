#include "game.h"

/* Returns 0 only for a player's unit whose player has the word at Player + 0x94 set to zero; otherwise 1. */
s32 Entity_UsesPositionalSound(const Entity *e)
{
    UnitExt *unit;
    Player *player;

    if ((e->state_flags & ENTITY_STATE_PLAYER) == 0) {
        return 1;
    }
    unit = e->ext.unit;
    player = unit->player;
    if (player == NULL) {
        return 1;
    }
    if (*(u32 *)((u8 *)player + 0x94) == 0) {
        return 0;
    }
    return 1;
}
