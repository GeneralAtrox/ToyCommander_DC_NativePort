#include "game.h"

/* Reads an int global variable; the script evaluates the variable's offset. */
s32 ScriptOp_GlobalVarInt(ScriptCtx *ctx)
{
    s32 offset = Script_EvalInt(ctx);
    u8 *var = World_GetGlobalVar(offset);

    return *(s32 *)var;
}
