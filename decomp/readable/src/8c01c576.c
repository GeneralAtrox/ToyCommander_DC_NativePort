#include "game.h"

/* Script op: evaluates the id operand as an int and returns that entity's health. */
s32 ScriptOp_GetHealth(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return Entity_GetHealth(entity_id);
}
