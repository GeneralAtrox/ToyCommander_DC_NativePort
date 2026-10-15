#include "game.h"

/* Halts an entity (ENTITY_SELF is the current one). A halted unit stops its motor sound and beams; a unit
 * whose bonus time was running also loses it and stops its engine sound. */
void Entity_HaltById(s32 id)
{
    Entity *entity;
    UnitExt *unit;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    entity = g_world->entities[id - 1];
    entity->state_flags |= ENTITY_STATE_HALTED;
    if ((entity->state_flags & ENTITY_STATE_HALTED_A) == 0) {
        return;
    }

    Unit_StopMotorSound(entity);
    Unit_ClearBeams(entity);
    if ((entity->state_flags & ENTITY_STATE_BONUS_TIME) == 0) {
        return;
    }

    unit = ENTITY_UNIT(entity);
    entity->state_flags &= ~ENTITY_STATE_BONUS_TIME;
    unit->bonus_start = 0;
    unit->bonus_end = 0;
    Unit_StopEngineSound(entity);
}
