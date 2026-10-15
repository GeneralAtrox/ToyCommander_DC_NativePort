#include "game.h"

/* Script op: reads a float variable of an entity. The entity id and the variable offset are both
 * evaluated from the script stream, in that order. */
f32 ScriptOp_EntityVarFloat(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 offset;
    f32 *value;

    entity_id = Script_EvalInt(ctx);
    offset = Script_EvalInt(ctx);
    value = (f32 *)Entity_GetVar(entity_id, offset);
    return *value;
}
