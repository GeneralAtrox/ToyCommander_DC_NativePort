#include "game.h"

/* Evaluates two integer operands from the script, then stores the first as the
 * value of the game value named by the second. */
s32 ScriptOp_SetGameValue(ScriptCtx *ctx)
{
    s32 value;
    s32 index;

    value = Script_EvalInt(ctx);
    index = Script_EvalInt(ctx);
    Game_SetValue(value, index);
    return 0;
}
