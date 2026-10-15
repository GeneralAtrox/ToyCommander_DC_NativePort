#include "game.h"

/* Resets an entity's rotation to the given Euler angles. Entities of kind 2 and up are changed; the grid
 * node is refreshed unless the entity has ENTITY_STATE_NO_GRID. */
void Entity_ResetRot(s32 entity_id, s32 angle_x, s32 angle_y, s32 angle_z)
{
    Entity *entity;
    RigidBody *body;

    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    entity = g_world->entities[entity_id - 1];
    body = entity->body;

    if (entity->desc->kind >= ENTITY_KIND_MIN_ATTACH) {
        Mat3_FromEuler(&body->xform.rot, angle_x, angle_y, angle_z);
        entity->event_flags |= ENTITY_EVENT_XFORM_SET;

        if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0) {
            GridNode_Update(&entity->grid);
        }
    }
}
