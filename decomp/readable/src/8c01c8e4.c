#include "game.h"

/* Script op: picks a level-select group from the script expression and opens the level select menu. */
s32 ScriptOp_LevelSelect(ScriptCtx *ctx)
{
    s32 group = Script_EvalInt(ctx);

    return Menu_RunLevelSelect(group);
}
