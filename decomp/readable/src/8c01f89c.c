#include "game.h"

/* Returns 1 if the entity (a kind 5 or higher target) was last shot by shooter_id, or by anyone when shooter_id
 * is 0 or less. Entity ids are 1-based; ENTITY_SELF means the current entity. */
s32 Entity_WasShotByB(s32 entity_id, s32 shooter_id)
{
    GameWorld *world;
    Entity *entity;
    Entity *shooter;
    EntityExtBase *ext;

    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return 0;
    }

    ext = entity->ext.base;
    if (shooter_id <= 0) {
        if (ext->shot_by == NULL) {
            return 0;
        }
        return 1;
    }

    shooter = world->entities[shooter_id - 1];
    if (ext->shot_by != shooter) {
        return 0;
    }
    return 1;
}
