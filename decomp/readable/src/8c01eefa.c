#include "game.h"

/* Moves an entity's body to (x, y, z). A mesh entity (kind 5 and up) with a mesh also gets the mesh's offset,
 * rotated by the body's rotation, added to the position. Entities of kind 2 and up then refresh their grid node
 * unless the grid is off for them. */
void Entity_SetPos(s32 entity_id, f32 x, f32 y, f32 z)
{
    GameWorld *world;
    Entity *entity;
    RigidBody *body;
    Mesh *mesh;
    s32 kind;
    u32 was_pos_set;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[entity_id - 1];
    body = entity->body;
    kind = entity->desc->kind;
    if (kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }

    body->xform.pos.x = x;
    body->xform.pos.y = y;
    body->xform.pos.z = z;

    /* kind 5 and up: mesh entities */
    if (kind >= 5) {
        was_pos_set = body->node_flags & MESH_NODE_POS_SET;
        body->node_flags &= ~MESH_NODE_POS_SET;
        mesh = ((MeshNode *)body)->mesh;
        if (was_pos_set != 0u && mesh != NULL) {
            Vec3 rotated_offset = { 0.0f, 0.0f, 0.0f };

            Mat3_MulVec3(&rotated_offset, &body->xform.rot, &mesh->offset);
            body->xform.pos.x = x + rotated_offset.x;
            body->xform.pos.y = y + rotated_offset.y;
            body->xform.pos.z = z + rotated_offset.z;
            body->node_flags |= MESH_NODE_POS_SET;
        }
    }

    entity->event_flags |= ENTITY_EVENT_XFORM_SET;
    if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0u) {
        GridNode_Update(&entity->grid);
    }
}
