#include "game.h"

/* Script op: evaluates an entity id and a byte offset, then reads the float
 * extension field at that location of the entity. */
f32 ScriptOp_ExtFieldFloat(ScriptCtx *ctx)
{
    s32 entityId;
    s32 offset;
    f32 *field;

    entityId = Script_EvalInt(ctx);
    offset = Script_EvalInt(ctx);
    field = (f32 *)Entity_GetExtField(entityId, offset);
    return *field;
}
