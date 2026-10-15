#include "game.h"

/* Makes entity_id the world's target: the target position follows the entity's body. Ids below
 * ENTITY_KIND_MIN_ATTACH (no body position of their own) and ENTITY_NONE are ignored. */
void World_SetTargetEntity(s32 entity_id)
{
    GameWorld *world;
    Entity *entity;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind >= ENTITY_KIND_MIN_ATTACH) {
        world->target_pos = &entity->body->xform.pos;
    }
}
