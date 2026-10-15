#include "game.h"

/* Evaluates the handle expression at ctx and stops the sound it names. The slot argument is unused. */
s32 ScriptOp_StopSound(ScriptCtx *ctx, s32 slot)
{
    s32 handle;

    (void)slot;
    handle = Script_EvalInt(ctx);
    Sound_StopFollow(handle);
    return 0;
}
