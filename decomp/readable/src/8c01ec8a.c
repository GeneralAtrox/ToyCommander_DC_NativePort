#include "game.h"

/* Distance between the bodies of two entities (ids are 1-based; ENTITY_SELF is the current entity).
 * Returns 1e9 when an id is none, both ids are the same, or an entity is halted or has no body. */
f32 Entity_DistanceTo(s32 id, s32 other_id)
{
    GameWorld *world;
    Entity **entities;
    Entity *entity;
    Entity *other;
    Vec3 entity_pos;
    Vec3 other_pos;

    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    if (id == ENTITY_NONE || other_id == ENTITY_NONE || id == other_id) {
        return 1000000000.0f;
    }

    world = g_world;
    entities = world->entities;
    entity = entities[id - 1];
    if ((entity->state_flags & ENTITY_STATE_HALTED) != 0u) {
        return 1000000000.0f;
    }
    other = entities[other_id - 1];
    if ((other->state_flags & ENTITY_STATE_HALTED) != 0u) {
        return 1000000000.0f;
    }
    if (entity->desc->kind < ENTITY_KIND_XFORM || other->desc->kind < ENTITY_KIND_XFORM) {
        return 1000000000.0f;
    }

    entity_pos = entity->body->xform.pos;
    other_pos = other->body->xform.pos;
    return sh4_fsqrt_rm(Vec3_DistanceSq(&entity_pos, &other_pos));
}
