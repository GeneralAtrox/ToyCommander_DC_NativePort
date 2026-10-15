#include "game.h"

/* Evaluates the unit id operand of the script op and restores that unit's stats. */
s32 ScriptOp_RestoreUnitStats(ScriptCtx *ctx)
{
    s32 unitId;

    unitId = Script_EvalInt(ctx);
    Unit_RestoreStats(unitId);
    return 0;
}
