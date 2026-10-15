#include "game.h"

/* Starts a motion on the current entity; the script id comes from an evaluated expression. */
s32 ScriptOp_StartMotion(ScriptCtx *ctx)
{
    s32 script_id;

    script_id = Script_EvalInt(ctx);
    Entity_StartMotion(g_currentEntityId, script_id, 0);
    return 0;
}
