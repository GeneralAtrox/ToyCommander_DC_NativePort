#include "game.h"

/* The X coordinate of an entity's centre: its position, or the mesh's offset applied to its transform. */
f32 Entity_GetCenterX(s32 entity_id)
{
    GameWorld *world = g_world;
    Entity *entity;
    RigidBody *body;
    Mesh *mesh;
    Vec3 center = {0};

    if (entity_id == ENTITY_NONE) {
        return 0.0f;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < 2) {
        return 0.0f;
    }
    body = entity->body;
    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return body->xform.pos.x;
    }

    if (body->model != NULL) {
        if ((body->node_flags & MESH_NODE_POS_SET) != 0u) {
            mesh = (Mesh *)body->model;
            Xmtrx_LoadTransform(&body->xform);
            Xmtrx_TranslateNeg(&mesh->offset);
            Xmtrx_StoreTranslation(&center);
        } else {
            center = body->xform.pos;
        }
    }
    return center.x;
}
