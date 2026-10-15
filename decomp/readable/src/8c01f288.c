#include "game.h"

/* Sets the z position of an entity's body and updates its grid node. A body with MESH_NODE_POS_SET keeps its
 * position as the mesh centre: the rotated mesh offset is taken out of the position, z is set, and the offset
 * is added back. */
void Entity_SetPosZ(s32 entity_id, f32 z)
{
    s32 id = entity_id;
    s32 kind;
    s32 has_offset;
    Entity *entity;
    MeshNode *node;
    Vec3 rotated_offset;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    entity = g_world->entities[id - 1];
    kind = entity->desc->kind;
    if (kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }

    node = (MeshNode *)entity->body;
    if (kind < ENTITY_KIND_MIN_TARGET) {
        node->xform.pos.z = z;
    } else {
        has_offset = (node->flags & MESH_NODE_POS_SET) != 0 && node->mesh != NULL;
        if (has_offset) {
            Mat3_MulVec3(&rotated_offset, &node->xform.rot, &node->mesh->offset);
            node->xform.pos.x = node->xform.pos.x - rotated_offset.x;
            node->xform.pos.y = node->xform.pos.y - rotated_offset.y;
            node->flags &= ~MESH_NODE_POS_SET;
        }

        node->xform.pos.z = z;

        if (has_offset) {
            Mat3_MulVec3(&rotated_offset, &node->xform.rot, &node->mesh->offset);
            node->xform.pos.x = node->xform.pos.x + rotated_offset.x;
            node->xform.pos.y = node->xform.pos.y + rotated_offset.y;
            node->xform.pos.z = node->xform.pos.z + rotated_offset.z;
            node->flags |= MESH_NODE_POS_SET;
        }
    }

    entity->event_flags |= ENTITY_EVENT_XFORM_SET;
    if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0) {
        GridNode_Update(&entity->grid);
    }
}
