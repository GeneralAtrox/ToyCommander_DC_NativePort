#include "game.h"

/* Logical OR of two script expressions. Both sides are always evaluated. */
s32 ScriptOp_Or(ScriptCtx *ctx)
{
    s32 left;
    s32 right;

    left = Script_EvalInt(ctx);
    right = Script_EvalInt(ctx);
    return left != 0 || right != 0;
}
