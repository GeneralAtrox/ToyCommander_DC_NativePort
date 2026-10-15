#include "game.h"

/* Attaches entity_id to other_id with a mode, if both entities are at least kind ENTITY_KIND_MIN_ATTACH.
 * ENTITY_SELF means the current entity. The attached flag is set on entity_id. */
void Entity_AttachTo(s32 entity_id, s32 other_id, u32 mode)
{
    GameWorld *world;
    Entity **entities;
    Entity *entity;
    Entity *other;
    EntityExtBase *ext;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (other_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    entities = world->entities;
    entity = entities[(u32)entity_id - 1u];
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }
    other = entities[(u32)other_id - 1u];
    if (other->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }

    entity->state_flags |= ENTITY_STATE_ATTACHED;
    ext = entity->ext.base;
    ext->attach_id = other_id;
    ext->attach_mode = mode;
}
