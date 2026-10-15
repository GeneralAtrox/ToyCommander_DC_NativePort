#include "game.h"

/* Sets the entity's Y rotation to angle, then passes the body and the angle to the rotation helper and
 * updates the entity's grid node unless the entity is marked NO_GRID. ENTITY_SELF means the current entity. */
void Entity_SetRotY(s32 entity_id, s32 angle)
{
    Entity **entities;
    Entity *entity;
    RigidBody *body;

    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    entities = g_world->entities;
    entity = entities[entity_id - 1];
    body = entity->body;
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }
    Mat3_SetRotY((Mat3 *)body, (u32)angle);
    entity->event_flags |= ENTITY_EVENT_XFORM_SET;
    if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0) {
        GridNode_Update(&entity->grid);
    }
}
