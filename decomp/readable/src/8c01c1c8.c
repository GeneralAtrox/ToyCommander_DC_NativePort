#include "game.h"

/* Script op: the address of an entity variable. The first operand is the entity id (0 gives a null
 * address without evaluating the offset); the second is the byte offset into its variables. */
s32 ScriptOp_EntityVarAddr(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 offset;
    u8 *var;

    entity_id = Script_EvalInt(ctx);
    if (entity_id == ENTITY_NONE) {
        return 0;
    }

    offset = Script_EvalInt(ctx);
    var = Entity_GetVar(entity_id, offset);
    return (s32)(uintptr_t)var;
}
