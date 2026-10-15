#include "game.h"

/* Starts a script thread as a sibling of the given thread: the new thread takes that thread's parent. The
 * script id comes from the expression at ctx; the thread runs on the current entity. */
s32 ScriptOp_StartSibling(ScriptCtx *ctx, s32 thread)
{
    s32 script_id = Script_EvalInt(ctx);

    Script_StartThread(g_currentEntityId, script_id, thread, SCRIPT_START_SIBLING);
    return 0;
}
