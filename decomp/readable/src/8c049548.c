#include "game.h"

/* Makes an entity follow a track: its motion starts at byte offset `offset` of script path_id, at pc 0. */
void Entity_StartTrack(s32 entity_id, s32 path_id, s32 offset)
{
    Entity *entity = g_world->entities[entity_id - 1];
    EntityMotion *motion = ENTITY_MOTION(entity);
    const u8 *script;

    if ((motion->flags & 0x20u) != 0u) {
        motion->flags &= ~0x20u;
    }
    motion->script_id = path_id;

    script = World_GetScript(path_id);
    motion->code = (const u16 *)(script + offset);
    motion->pc = 0;
    motion->value_10 = -1;

    Entity_SyncTrackBodyFlag(entity);
}
