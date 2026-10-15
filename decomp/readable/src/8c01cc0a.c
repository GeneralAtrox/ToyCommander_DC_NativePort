#include "game.h"

/* Returns 1 when value <= Script_EvalFloat(ctx), else 0. A NaN on either side gives 1. */
s32 ScriptCase_ValueLeF(ScriptCtx *ctx, f32 value)
{
    f32 bound = Script_EvalFloat(ctx);

    return (value > bound) ? 0 : 1;
}
