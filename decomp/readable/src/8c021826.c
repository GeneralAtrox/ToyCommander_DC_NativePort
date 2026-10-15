#include "game.h"

/* Sets the entity whose position snaps to the centre of from_id (from_id 0 cancels it). Only entities of kind 7 and
 * up snap, and only towards an entity of kind 2 and up. */
void Entity_SetSnapPosFrom(s32 id, s32 from_id)
{
    GameWorld *world;
    Entity **table;
    Entity *entity;
    Entity *source;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    table = world->entities;
    entity = table[id - 1];
    if (entity->desc->kind < ENTITY_KIND_FIRST_BODY) {
        return;
    }

    if (from_id == ENTITY_NONE) {
        if ((entity->state_flags & ENTITY_STATE_SNAP_POS) == 0) {
            return;
        }
        entity->snap_pos_from = NULL;
        entity->state_flags &= ~ENTITY_STATE_SNAP_POS;
        return;
    }

    source = table[from_id - 1];
    if (source->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }
    entity->snap_pos_from = source;
    entity->state_flags |= ENTITY_STATE_SNAP_POS;
}
