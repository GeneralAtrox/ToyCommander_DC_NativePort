#include "game.h"

/* Script op: the id of the entity currently running the script. The context is not needed. */
s32 ScriptOp_CurrentEntityId(ScriptCtx *ctx)
{
    (void)ctx;
    return g_currentEntityId;
}
