#include "game.h"

/* Returns 1 if the given value is greater than the float expression at ctx, else 0. */
s32 ScriptCase_ValueGtF(ScriptCtx *ctx, f32 value)
{
    f32 expected = Script_EvalFloat(ctx);

    if (value > expected) {
        return 1;
    }
    return 0;
}
