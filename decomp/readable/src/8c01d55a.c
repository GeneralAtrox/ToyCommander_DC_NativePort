#include "game.h"

/* Sets an entity reference: the first operand is the address of the EntityRef, the second the entity id. */
s32 ScriptOp_SetEntityRef(ScriptCtx *ctx)
{
    u32 ref_addr;
    s32 entity_id;

    ref_addr = (u32)Script_EvalInt(ctx);
    entity_id = Script_EvalInt(ctx);
    EntityRef_Set((EntityRef *)(uintptr_t)ref_addr, entity_id);
    return 0;
}
