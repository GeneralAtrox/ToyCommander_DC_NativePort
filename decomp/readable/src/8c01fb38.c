#include "game.h"

/* Sets a unit's health, capped at its max_health. Entities without unit data (kind below 7) are ignored. */
void Entity_SetHealth(s32 entity_id, s32 health)
{
    GameWorld *world;
    Entity *entity;
    UnitExt *unit;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_FIRST_BODY) {
        return;
    }
    unit = ENTITY_UNIT(entity);
    if (health > unit->max_health) {
        health = unit->max_health;
    }
    unit->health = health;
}
