#include "game.h"

/* Returns the view index of the entity named by the script expression at ctx. */
s32 ScriptOp_GetViewIndex(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return Entity_GetViewIndex(entity_id);
}
