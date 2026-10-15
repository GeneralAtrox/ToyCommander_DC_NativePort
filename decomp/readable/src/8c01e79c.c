#include "game.h"

/* Reads the unit id from the script expression, resets that unit, and returns 0. */
s32 ScriptOp_ResetUnit(ScriptCtx *ctx)
{
    s32 unitId;

    unitId = Script_EvalInt(ctx);
    Unit_ResetById(unitId);
    return 0;
}
