#include "game.h"

/* Evaluates two script operands (entity id, then slot) and binds the entity to the menu slot. */
s32 ScriptOp_BindMenuSlot(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 slot;

    entity_id = Script_EvalInt(ctx);
    slot = Script_EvalInt(ctx);
    Menu_BindSlot(entity_id, slot);
    return 0;
}
