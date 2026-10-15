#include "game.h"

/* Sets the Y position of an entity's body. When the body's position includes the mesh offset
 * (MESH_NODE_POS_SET), the offset is taken out, the Y is set, and the offset is added back. */
void Entity_SetPosY(s32 entity_id, f32 y)
{
    s32 id;
    GameWorld *world;
    Entity *entity;
    MeshNode *node;
    Mesh *mesh;
    Vec3 offset_world = { 0.0f, 0.0f, 0.0f };

    if (entity_id == ENTITY_NONE) {
        return;
    }
    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }

    node = (MeshNode *)entity->body;
    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        node->xform.pos.y = y;
    } else {
        mesh = node->mesh;
        if ((node->flags & MESH_NODE_POS_SET) == 0 || mesh == NULL) {
            node->xform.pos.y = y;
        } else {
            Mat3_MulVec3(&offset_world, &node->xform.rot, &mesh->offset);
            node->xform.pos.x = node->xform.pos.x - offset_world.x;
            node->xform.pos.z = node->xform.pos.z - offset_world.z;
            node->flags &= ~MESH_NODE_POS_SET;
            node->xform.pos.y = y;

            Mat3_MulVec3(&offset_world, &node->xform.rot, &mesh->offset);
            node->xform.pos.x = node->xform.pos.x + offset_world.x;
            node->xform.pos.y = node->xform.pos.y + offset_world.y;
            node->xform.pos.z = node->xform.pos.z + offset_world.z;
            node->flags |= MESH_NODE_POS_SET;
        }
    }

    entity->event_flags |= ENTITY_EVENT_XFORM_SET;
    if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0) {
        GridNode_Update(&entity->grid);
    }
}
