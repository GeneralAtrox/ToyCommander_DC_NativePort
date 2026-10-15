#include "game.h"

/* Script case test: 1 when value differs from the case expression's integer value, else 0. */
s32 ScriptCase_Ne(ScriptCtx *ctx, s32 value)
{
    s32 caseValue = Script_EvalInt(ctx);

    return value != caseValue ? 1 : 0;
}
