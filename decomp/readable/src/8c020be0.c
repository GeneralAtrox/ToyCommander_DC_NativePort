#include "game.h"

/* Explodes an entity at the point of its body given by point. entity_id -1 means the current entity. Only
 * entities from kind ENTITY_KIND_MIN_FLAGS on can explode. */
void Entity_Explode(s32 entity_id, s32 point, s32 damage, f32 radius, f32 force)
{
    GameWorld *world;
    Entity *entity;
    Transform frame;

    if (entity_id == 0) {
        return;
    }
    if (entity_id == -1) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_FLAGS) {
        return;
    }

    RigidBody_GetPointTransform(&frame, entity->body, (u32)point);
    Explosion_Apply(entity, &frame.pos, damage, radius, force);
}
