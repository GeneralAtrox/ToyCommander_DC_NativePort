#include "game.h"

/* Moves an entity's body to a locator's position. Entity 0 or locator 0 does nothing; kinds below
 * ENTITY_KIND_MIN_ATTACH have no body to move. For bodies of kind ENTITY_KIND_MIN_TARGET and up the
 * mesh offset flag is cleared while the position is set, and restored afterwards if it was set. */
void Entity_SetPosToLocator(s32 entity_id, s32 locator_id)
{
    GameWorld *world;
    Entity *entity;
    Transform *locator;
    RigidBody *body;
    u32 offset_was_added;
    s32 kind;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (locator_id == 0) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }

    locator = World_GetLocator(locator_id);

    kind = entity->desc->kind;
    body = entity->body;
    if (kind >= ENTITY_KIND_MIN_TARGET) {
        offset_was_added = body->node_flags & MESH_NODE_POS_SET;
        body->node_flags &= ~MESH_NODE_POS_SET;
        body->xform.pos = locator->pos;
        if (offset_was_added != 0) {
            Body_SetMeshOffsetAdded(body, 1);
        }
    } else {
        body->xform.pos = locator->pos;
    }

    GridNode_Update(&entity->grid);
}
