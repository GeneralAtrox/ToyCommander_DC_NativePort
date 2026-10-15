#include "game.h"

/* The y coordinate of an entity's centre, 0 for no entity or one without a body. Kinds below 5 use the body's
 * position; the others ask MeshNode_GetCenter. */
f32 Entity_GetCenterY(s32 entity_id)
{
    GameWorld *world;
    Entity *entity;
    RigidBody *body;
    Vec3 center = { 0.0f, 0.0f, 0.0f };
    s32 id;
    s32 kind;

    if (entity_id == ENTITY_NONE) {
        return 0.0f;
    }
    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    kind = entity->desc->kind;
    if (kind < ENTITY_KIND_XFORM) {
        return 0.0f;
    }
    body = entity->body;
    if (kind < 5) {
        /* 5 is ENTITY_KIND_STATIC: these bodies are a plain Transform */
        return body->xform.pos.y;
    }
    MeshNode_GetCenter(&center, (MeshNode *)body);
    return center.y;
}
