#include "game.h"

/* Drops the views of entity id (ENTITY_SELF = the current entity) when its kind is 10 or more (list B kinds). */
void Entity_DropViewsById(s32 id)
{
    GameWorld *world;
    Entity *ent;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    ent = world->entities[id - 1];
    if (ent->desc->kind > 9) {
        Viewports_DropEntity(ent);
    }
}
