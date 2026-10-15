#include "game.h"

/* Makes entity id copy the rotation of entity from_id once (ENTITY_STATE_SNAP_ROT). from_id 0 cancels it. */
void Entity_SetSnapRotFrom(s32 id, s32 from_id)
{
    GameWorld *world = g_world;
    Entity *entity;
    Entity *from;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entity = world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_FIRST_BODY) {
        return;
    }

    if (from_id == ENTITY_NONE) {
        if ((entity->state_flags & ENTITY_STATE_SNAP_ROT) == 0) {
            return;
        }
        entity->snap_rot_from = NULL;
        entity->state_flags &= ~ENTITY_STATE_SNAP_ROT;
        return;
    }

    from = world->entities[from_id - 1];
    if (from->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }
    entity->snap_rot_from = from;
    entity->state_flags |= ENTITY_STATE_SNAP_ROT;
}
