#include "game.h"

/* Damages a unit by amount. entity_id is 1-based; -1 means the current entity. Only units (kind >= 7) take damage. */
void Entity_Damage(s32 entity_id, s32 amount)
{
    Entity *entity;
    UnitExt *unit;

    if (entity_id == 0 || amount <= 0) {
        return;
    }
    if (entity_id == -1) {
        entity_id = g_currentEntityId;
    }
    entity = g_world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_UNIT) {
        return;
    }

    unit = ENTITY_UNIT(entity);
    Unit_RumbleOnDamage(entity, amount);
    unit->health -= amount;
    entity->state_flags |= ENTITY_STATE_HIT;
    ENTITY_HIT_TIME(entity) = g_gameTime;
}
