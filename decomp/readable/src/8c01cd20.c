#include "game.h"

/* Starts a child thread of the given thread for the script id the expression evaluates to. */
s32 ScriptOp_StartChild(ScriptCtx *ctx, s32 thread)
{
    s32 script_id = Script_EvalInt(ctx);

    Script_StartThread(g_currentEntityId, script_id, thread, SCRIPT_START_CHILD);
    return 0;
}
