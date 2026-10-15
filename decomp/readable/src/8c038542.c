#include "game.h"

/* Draws the shadow of each entity on the world's shadow list that is not halted and has the blocking bit set. */
void World_DrawShadows(void)
{
    GameWorld *world;
    Entity *entity;
    EntityExtBase *ext;
    u32 state_flags;

    world = g_world;
    if (WORLD_SHADOW_COUNT(world) == 0) {
        return;
    }
    entity = WORLD_SHADOW_LIST(world);
    while (entity != NULL) {
        ext = entity->ext.base;
        state_flags = entity->state_flags;
        if ((state_flags & ENTITY_STATE_HALTED) == 0 && (state_flags & ENTITY_STATE_BLOCKING) != 0) {
            Entity_DrawShadow(entity);
        }
        entity = ENTITY_EXT_SHADOW_NEXT(ext);
    }
}
