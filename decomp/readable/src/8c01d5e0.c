#include "game.h"

/* Script op: jump the current entity to the track label given by the two integer operands (path, then label). */
s32 ScriptOp_TrackGotoLabel(ScriptCtx *ctx)
{
    s32 path_id;
    s32 label;

    path_id = Script_EvalInt(ctx);
    label = Script_EvalInt(ctx);
    Entity_JumpToTrackLabel(g_currentEntityId, path_id, label);
    return 0;
}
