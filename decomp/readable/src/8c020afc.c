#include "game.h"

/* Returns 1 when the entity's animation has ended (bit 0x2 of anim_result), 0 otherwise or for no entity. */
s32 Entity_AnimEndedById(s32 id)
{
    GameWorld *world;
    Entity *entity;

    if (id == ENTITY_NONE) {
        return 0;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    if ((entity->ext.base->anim_result & 2) == 0) {
        return 0;
    }
    return 1;
}
