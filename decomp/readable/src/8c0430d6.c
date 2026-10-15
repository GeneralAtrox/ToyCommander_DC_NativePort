#include "game.h"

/* Runs the triggers of the slot named by the entity with the given 1-based id. */
void Entity_RunTriggers(s32 id)
{
    Entity *entity;

    entity = g_world->entities[id - 1];
    Slot_RunTriggers((s32)entity->unknown_104);
}
