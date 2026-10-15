#include "game.h"

/* Evaluates the script expression at ctx and drops the views of the entity it names. */
s32 ScriptOp_DropViews(ScriptCtx *ctx)
{
    s32 entityId;

    entityId = Script_EvalInt(ctx);
    Entity_DropViewsById(entityId);
    return 0;
}
