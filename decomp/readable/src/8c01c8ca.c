#include "game.h"

/* Evaluates the group and the number of a level, then returns the description text id of that level. */
s32 ScriptOp_LevelDescTextId(ScriptCtx *ctx)
{
    s32 group = Script_EvalInt(ctx);
    s32 number = Script_EvalInt(ctx);

    return Level_GetDescTextId(group, number);
}
