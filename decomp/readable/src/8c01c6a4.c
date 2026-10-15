#include "game.h"

/* Finds the unit of the team given by the script's first operand that is nearest to the current entity. */
s32 ScriptOp_SelfNearestUnitOfTeam(ScriptCtx *ctx)
{
    s32 team;
    s32 currentId;

    team = Script_EvalInt(ctx);
    currentId = g_currentEntityId;
    return Unit_FindNearestOfTeam(currentId, team);
}
