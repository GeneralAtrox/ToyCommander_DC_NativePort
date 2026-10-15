#include "game.h"

// Evaluates the operand as a float and returns its negation.
f32 ScriptOp_NegFloat(ScriptCtx *ctx)
{
    f32 value = Script_EvalFloat(ctx);

    return -value;
}
