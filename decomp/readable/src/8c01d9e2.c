#include "game.h"

/* Script op: the first operand is the entity id, the second the on/off flag; both are evaluated
 * in that order before Entity_SetActive is called. Returns 0. */
s32 ScriptOp_SetActive(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 on;

    entity_id = Script_EvalInt(ctx);
    on = Script_EvalInt(ctx);
    Entity_SetActive(entity_id, on);
    return 0;
}
