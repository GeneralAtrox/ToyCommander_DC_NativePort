#include "game.h"

/* Address of an entity's variable at byte offset 'offset'. entity_id is a 1-based index into
 * g_world->entities; ENTITY_SELF means the current entity. The entity's variable block base is
 * stored at Entity + 0x110, which the Entity struct does not name yet. */
u8 *Entity_GetVar(s32 entity_id, s32 offset)
{
    GameWorld *world = g_world;
    Entity *entity;
    u32 vars;
    s32 index = entity_id;

    if (entity_id == ENTITY_SELF) {
        index = g_currentEntityId;
    }
    entity = world->entities[index - 1];
    vars = *(u32 *)((u8 *)entity + 0x110);
    return (u8 *)(uintptr_t)(vars + (u32)offset);
}
