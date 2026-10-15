#include "game.h"

/* Evaluates an integer script expression and returns its value as a float. */
f32 ScriptOp_IntToFloat(ScriptCtx *ctx)
{
    s32 value = Script_EvalInt(ctx);

    return (f32)value;
}
