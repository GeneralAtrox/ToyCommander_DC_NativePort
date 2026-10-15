#include "game.h"

/* 1 if the entity is a body (kind >= 7) whose rigid body is asleep, else 0. ENTITY_SELF means the current entity. */
s32 Entity_IsBodyAsleep(s32 entity_id)
{
    GameWorld *world;
    Entity *entity;
    RigidBody *body;
    s32 id;

    if (entity_id == ENTITY_NONE) {
        return 0;
    }
    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_FIRST_BODY) {
        return 0;
    }
    body = entity->body;
    if ((body->flags & RIGID_ASLEEP) == 0) {
        return 0;
    }
    return 1;
}
