#include "game.h"

/* Halts the entity the running script belongs to. */
s32 ScriptOp_HaltCurrentEntity(void)
{
    Entity_HaltById(g_currentEntityId);
    return 0;
}
