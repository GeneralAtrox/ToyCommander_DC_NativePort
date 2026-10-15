#include "game.h"

/* Evaluates three float expressions from the script in order and stores them as the shared world head. */
s32 ScriptOp_SetWorldHead(ScriptCtx *ctx, s32 slot)
{
    f32 *worldHead = (f32 *)g_sharedWorldHead;

    (void)slot;
    worldHead[0] = Script_EvalFloat(ctx);
    worldHead[1] = Script_EvalFloat(ctx);
    worldHead[2] = Script_EvalFloat(ctx);
    return 0;
}
