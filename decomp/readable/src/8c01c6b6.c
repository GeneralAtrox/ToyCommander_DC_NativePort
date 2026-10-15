#include "game.h"

/* Finds the entity nearest to the current entity among the targets of the team given by the expression. */
s32 ScriptOp_SelfNearestTargetOfTeam(ScriptCtx *ctx)
{
    s32 team;

    team = Script_EvalInt(ctx);
    return Entity_FindNearestTargetOfTeam(g_currentEntityId, team);
}
