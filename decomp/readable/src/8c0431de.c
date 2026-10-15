#include "game.h"

/* The script id an entity starts at spawn: a variable in its kind data or its variables, at the byte offset its
 * description gives. 0 = none. */
static s32 Scripts_ReadEntityScript(Entity *entity)
{
    const EntityDesc *desc = entity->desc;
    s32 offset = ENTITY_DESC_SCRIPT_VAR(desc);
    u32 source = ENTITY_DESC_SCRIPT_SOURCE(desc);

    if (offset < 0) {
        return 0;
    }
    if (source == SCRIPT_SOURCE_EXT) {
        return *(s32 *)((u8 *)entity->ext.base + offset);
    }
    if (source == SCRIPT_SOURCE_VARS) {
        return *(s32 *)(entity->vars + offset);
    }
    return 0;
}

/* Starts the spawn script of every entity that has one, in id order. The first thread of an entity is kept in
 * its script slot. g_currentEntityId is the loop counter, so it ends one past the last entity. */
void Scripts_StartAll(void)
{
    s32 scriptId;
    s32 thread;

    g_currentEntityId = 1;
    while (g_currentEntityId <= WORLD_ENTITY_COUNT(g_world)) {
        Entity *entity = g_world->entities[g_currentEntityId - 1];

        scriptId = Scripts_ReadEntityScript(entity);
        if (scriptId != 0) {
            thread = Script_StartThread(g_currentEntityId, scriptId, SCRIPT_NO_THREAD, SCRIPT_START_CHILD);
            if (thread != SCRIPT_NO_THREAD && ENTITY_SCRIPT_THREAD(entity) == SCRIPT_NO_THREAD) {
                ENTITY_SCRIPT_THREAD(entity) = thread;
            }
        }
        g_currentEntityId += 1;
    }
}
