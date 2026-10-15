#include "game.h"

/* The id of the entity that last attacked entity id (ENTITY_SELF is the current one): its attacker if it has one,
 * else the owner of its last tracer hit. 0 when the entity has no such source or is too low a kind to have one. */
s32 Entity_GetAttackerId(s32 id)
{
    GameWorld *world;
    Entity *entity;
    EntityExtBase *ext;

    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return 0;
    }
    ext = entity->ext.base;
    if (ext->attacker != NULL) {
        return (s32)ext->attacker->value_84;
    }
    if (ext->shot_by == NULL) {
        return 0;
    }
    return (s32)ext->shot_by->value_84;
}
