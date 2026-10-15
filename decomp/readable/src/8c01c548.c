#include "game.h"

/* Random value in [0, range) for the script expression's operand; 0 when the range is 0. */
s32 ScriptOp_Random(ScriptCtx *ctx)
{
    s32 range;
    s32 value;
    u64 result;

    range = Script_EvalInt(ctx);
    if (range == 0) {
        return 0;
    }

    value = rand();
    result = Shc_ModS32(range, value);
    return (s32)result;
}
