#include "game.h"

/* Script op: the entity id is an expression operand; returns that entity's view field 8. */
s32 ScriptOp_EntityViewField8(ScriptCtx *ctx)
{
    s32 entityId = Script_EvalInt(ctx);

    return (s32)Entity_GetViewField8(entityId);
}
