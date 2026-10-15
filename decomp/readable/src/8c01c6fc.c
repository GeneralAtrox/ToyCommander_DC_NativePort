#include "game.h"

/* Motion program counter of the entity named by the script expression operand. */
s32 ScriptOp_GetMotionPc(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);

    return Entity_GetMotionPc(entity_id);
}
