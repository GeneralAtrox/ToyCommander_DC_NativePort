#include "game.h"

/* Reads the group and number operands of a level-text expression and returns the text id of that level. */
s32 ScriptOp_LevelTextId(ScriptCtx *ctx)
{
    s32 group;
    s32 number;

    group = Script_EvalInt(ctx);
    number = Script_EvalInt(ctx);
    return Level_GetTextId(group, number);
}
