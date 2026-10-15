#include "game.h"

/* Returns whether the entity was last hit by a tracer fired by shooter_id. With shooter_id > 0 it compares the
 * owner against that entity; otherwise it reports whether the entity was shot by anyone. Entities of kind below
 * ENTITY_KIND_MIN_TARGET are never shot-by tracked. */
s32 Entity_WasShotBy(s32 entity_id, s32 shooter_id)
{
    GameWorld *world = g_world;
    Entity *entity;
    Entity *shooter;
    Entity *shot_by;
    s32 index;

    if (entity_id == ENTITY_SELF) {
        index = g_currentEntityId - 1;
    } else {
        index = entity_id - 1;
    }
    entity = world->entities[index];
    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return 0;
    }
    shot_by = entity->ext.base->shot_by;
    if (shooter_id > 0) {
        shooter = world->entities[shooter_id - 1];
        return (shot_by == shooter) ? 1 : 0;
    }
    return (shot_by != NULL) ? 1 : 0;
}
