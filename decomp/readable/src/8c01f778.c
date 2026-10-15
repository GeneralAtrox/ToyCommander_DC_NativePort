#include "game.h"

/* Whether entity entity_id targets target_id. A target_id above 0 names the entity to test for; otherwise the
 * answer is whether the entity has any target. */
s32 Entity_IsTargeting(s32 entity_id, s32 target_id)
{
    GameWorld *world = g_world;
    Entity **entities = world->entities;
    Entity *entity;
    EntityExtBase *ext;
    s32 id = entity_id;

    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entity = entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return 0;
    }

    ext = entity->ext.base;
    if (target_id > 0) {
        return ext->target == entities[target_id - 1];
    }
    return ext->target != NULL;
}
