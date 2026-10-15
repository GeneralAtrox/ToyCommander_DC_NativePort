#include "game.h"

/* Sets or clears bit 0x800000 of an entity's state_flags. Only entities of kind 6 and up get the bit. */
void Entity_SetFlag800000(s32 id, s32 on)
{
    GameWorld *world;
    Entity *entity;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind > 5) {
        if (on == 0) {
            entity->state_flags &= ~0x00800000u;
        } else {
            entity->state_flags |= 0x00800000u;
        }
    }
}
