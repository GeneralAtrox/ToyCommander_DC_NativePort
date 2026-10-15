#include "game.h"

/* Parenthesised expression: the operand is simply evaluated as an int expression. */
s32 ScriptOp_Paren(ScriptCtx *ctx)
{
    return Script_EvalInt(ctx);
}
