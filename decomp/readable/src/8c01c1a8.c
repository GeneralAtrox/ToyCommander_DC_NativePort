#include "game.h"

/* Script op: evaluates an entity id and a variable offset, returns that entity's s32 variable. */
s32 ScriptOp_EntityVarInt(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 offset;
    u8 *var;

    entity_id = Script_EvalInt(ctx);
    offset = Script_EvalInt(ctx);
    var = Entity_GetVar(entity_id, offset);
    return *(s32 *)var;
}
