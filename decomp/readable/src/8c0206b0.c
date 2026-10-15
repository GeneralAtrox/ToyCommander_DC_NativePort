#include "game.h"

/* Moves an entity's body to a locator and refreshes the entity's grid node. A body with its mesh offset added
 * has the offset removed while its transform is replaced, and added back afterwards. */
void Entity_MoveToLocator(s32 entity_id, s32 locator_id)
{
    s32 entity_index;
    GameWorld *world;
    Entity *entity;
    Transform *locator;
    RigidBody *body;
    u32 offset_added;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (locator_id == 0) {
        return;
    }

    entity_index = entity_id;
    if (entity_id == ENTITY_SELF) {
        entity_index = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_index - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }

    locator = World_GetLocator(locator_id);
    body = entity->body;
    if (entity->desc->kind >= ENTITY_KIND_MIN_TARGET) {
        offset_added = body->node_flags & MESH_NODE_POS_SET;
        if (offset_added != 0) {
            Body_SetMeshOffsetAdded(body, 0);
        }
        body->xform = *locator;
        if (offset_added != 0) {
            Body_SetMeshOffsetAdded(body, 1);
        }
    } else {
        body->xform = *locator;
    }

    entity->event_flags |= ENTITY_EVENT_XFORM_SET;
    GridNode_Update(&entity->grid);
}
