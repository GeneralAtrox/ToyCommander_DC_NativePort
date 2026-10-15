#include "game.h"

/* Z coordinate of an entity's centre. No entity, or a kind with no body, gives 0; a kind below
 * ENTITY_KIND_STATIC takes the body's position (its body is a Transform); the others use the mesh node's centre. */
f32 Entity_GetCenterZ(s32 entity_id)
{
    GameWorld *world;
    Entity *entity;
    const EntityDesc *desc;
    RigidBody *body;
    Vec3 center = { 0.0f, 0.0f, 0.0f };

    if (entity_id == ENTITY_NONE) {
        return 0.0f;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    desc = entity->desc;
    if (desc->kind < ENTITY_KIND_XFORM) {
        return 0.0f;
    }
    body = entity->body;
    if (desc->kind < 5) { /* 5 = ENTITY_KIND_STATIC */
        return body->xform.pos.z;
    }
    MeshNode_GetCenter(&center, (const MeshNode *)body);
    return center.z;
}
