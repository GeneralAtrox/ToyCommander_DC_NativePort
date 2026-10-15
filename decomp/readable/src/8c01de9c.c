#include "game.h"

/* Script op: evaluates an entity id and a value from the script, then stores the value in the entity. */
s32 ScriptOp_SetValue114(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 value;

    entity_id = Script_EvalInt(ctx);
    value = Script_EvalInt(ctx);
    Entity_SetValue114(entity_id, (u32)value);
    return 0;
}
