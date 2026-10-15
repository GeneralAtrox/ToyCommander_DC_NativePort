#include "game.h"

/* Spawns a world object at the position of an entity's rigid body. Entities of kind 2 and up only;
 * ENTITY_SELF means the current entity. */
void Entity_SpawnObject(s32 entity_id, s32 mesh_id, s32 res_id, s32 count, u32 value)
{
    Entity *entity;
    RigidBody *body;

    if (entity_id == 0 || mesh_id == 0) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    entity = g_world->entities[entity_id - 1];
    if (entity->desc->kind < 2) {
        return;
    }
    body = entity->body;
    World_SpawnObject(&body->xform.pos, mesh_id, res_id, count, value);
}
