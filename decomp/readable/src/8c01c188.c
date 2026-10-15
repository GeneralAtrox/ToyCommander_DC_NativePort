#include "game.h"

/* Reads an entity id and a byte offset as script expressions, then returns the
   32-bit extended field they select. */
s32 ScriptOp_ExtFieldInt(ScriptCtx *ctx)
{
    s32 entityId;
    s32 offset;
    u8 *field;

    entityId = Script_EvalInt(ctx);
    offset = Script_EvalInt(ctx);
    field = Entity_GetExtField(entityId, offset);
    return *(s32 *)field;
}
