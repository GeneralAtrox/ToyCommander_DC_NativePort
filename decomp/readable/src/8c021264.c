#include "game.h"

/* The index of the viewport that follows entity_id, or -1 when no active viewport follows it.
 * ENTITY_SELF stands for the current entity. */
s32 Entity_GetViewIndex(s32 entity_id)
{
    s32 id = entity_id;
    Entity **entities;
    Entity *entity;
    s32 i;

    if (id == ENTITY_NONE) {
        return -1;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    entities = g_world->entities;
    entity = entities[id - 1];
    for (i = 0; i < VIEWPORT_COUNT; i++) {
        if ((g_viewports[i].flags & VIEWPORT_ACTIVE) != 0 && g_viewports[i].followed == entity) {
            return i;
        }
    }
    return -1;
}
