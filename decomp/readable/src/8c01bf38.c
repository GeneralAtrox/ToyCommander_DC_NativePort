#include "game.h"

/* Evaluates the two operands that follow the opcode in the script and returns their sum. */
f32 ScriptOp_AddFloat(ScriptCtx *ctx)
{
    f32 first = Script_EvalFloat(ctx);
    f32 second = Script_EvalFloat(ctx);

    return first + second;
}
