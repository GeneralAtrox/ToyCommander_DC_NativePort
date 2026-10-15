#include "game.h"

/* Evaluates the unit id from the script expression, saves that unit's stats, and returns 0. */
s32 ScriptOp_SaveUnitStats(ScriptCtx *ctx)
{
    s32 unitId = Script_EvalInt(ctx);

    Unit_SaveStats(unitId);
    return 0;
}
