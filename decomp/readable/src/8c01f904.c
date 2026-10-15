#include "game.h"

/* Whether the entity with this id (0 = none, -1 = the current entity) is in the zone. Halted entities and
 * entities below kind 5 are never in a zone. */
s32 Entity_IsInZoneById(s32 entity_id, s32 zone_id)
{
    GameWorld *world;
    Entity *entity;

    if (entity_id == ENTITY_NONE) {
        return 0;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return 0;
    }
    if (entity->state_flags & ENTITY_STATE_HALTED) {
        return 0;
    }
    if (zone_id == 0) {
        return 0;
    }
    return Entity_IsInZone(entity, zone_id);
}
