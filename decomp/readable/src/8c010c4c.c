#include "game.h"

/* Sets the unit's health back to its maximum. Returns 1 if health was raised, 0 if the unit is halted
 * or already at full health. */
s32 Unit_RefillHealth(Entity *unit)
{
    UnitExt *ext;

    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }

    ext = ENTITY_UNIT(unit);
    if (ext->health >= ext->max_health) {
        return 0;
    }

    ext->health = ext->max_health;
    return 1;
}
