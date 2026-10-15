#include "game.h"

/* Evaluates the entity id operand, then returns that entity's value 118 (tail call). */
s32 ScriptOp_GetValue118(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return (s32)Entity_GetValue118(entity_id);
}
