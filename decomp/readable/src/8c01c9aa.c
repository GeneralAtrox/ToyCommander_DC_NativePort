#include "game.h"

/* Script op: true if the level named by the expression's group is done. */
s32 ScriptOp_BonusLevelDone(ScriptCtx *ctx)
{
    s32 group = Script_EvalInt(ctx);

    return Progress_IsBonusLevelDone(group);
}
