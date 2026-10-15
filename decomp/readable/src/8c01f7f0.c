#include "game.h"

/* Returns 1 when the last explosion that hit entity_id came from attacker_id. attacker_id <= 0 asks whether
 * the entity has any attacker at all. Entities below ENTITY_KIND_MIN_TARGET have no attacker field. */
s32 Entity_WasAttackedBy(s32 entity_id, s32 attacker_id)
{
    GameWorld *world;
    Entity *entity;
    EntityExtBase *ext;
    Entity *attacker;

    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return 0;
    }
    ext = entity->ext.base;
    if (attacker_id <= 0) {
        return ext->attacker != NULL;
    }
    attacker = world->entities[attacker_id - 1];
    return ext->attacker == attacker;
}
