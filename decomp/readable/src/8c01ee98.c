#include "game.h"

/* Sets the Z rotation of an entity's body and marks the entity as transform-set. The grid node is
 * refreshed unless the entity has ENTITY_STATE_NO_GRID. */
void Entity_SetRotZ(s32 entity_id, s32 angle)
{
    s32 id = entity_id;
    Entity *entity;
    RigidBody *body;

    if (entity_id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entity = g_world->entities[id - 1];
    body = entity->body;
    if (entity->desc->kind >= ENTITY_KIND_MIN_ATTACH) {
        Mat3_SetRotZ(&body->xform.rot, angle);
        entity->event_flags |= ENTITY_EVENT_XFORM_SET;
        if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0) {
            GridNode_Update(&entity->grid);
        }
    }
}
