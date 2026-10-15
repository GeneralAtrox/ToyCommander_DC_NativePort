#include "game.h"

/* Script op: evaluates the entity id, then the value, and sets the entity's variable at offset 0x124. */
s32 ScriptOp_SetValue124(ScriptCtx *ctx)
{
    s32 entity_id;
    u32 value;

    entity_id = Script_EvalInt(ctx);
    value = Script_EvalInt(ctx);
    Entity_SetValue124(entity_id, value);
    return 0;
}
