#include "game.h"

/* Reads a float global variable; the script supplies its offset in the global block. */
f32 ScriptOp_GlobalVarFloat(ScriptCtx *ctx)
{
    s32 offset = Script_EvalInt(ctx);
    f32 *var = (f32 *)World_GetGlobalVar(offset);

    return *var;
}
