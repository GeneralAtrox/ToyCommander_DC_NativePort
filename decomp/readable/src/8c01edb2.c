#include "game.h"

/* Sets the X rotation of an entity's body (kinds from ENTITY_KIND_MIN_ATTACH on), marks the entity as
 * transformed by a script, and refreshes its grid node unless the entity is kept out of the grid. */
void Entity_SetRotX(s32 entity_id, s32 angle)
{
    GameWorld *world;
    Entity *entity;
    RigidBody *body;

    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    body = entity->body;
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }

    Mat3_SetRotX(&body->xform.rot, angle);
    entity->event_flags |= ENTITY_EVENT_XFORM_SET;
    if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0u) {
        GridNode_Update(&entity->grid);
    }
}
