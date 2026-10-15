#include "game.h"

/* Script op: attaches an entity to another. The operands are evaluated in order:
 * the entity id, the other entity id, then the attach mode. */
s32 ScriptOp_AttachTo(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 other_id;
    u32 mode;

    entity_id = Script_EvalInt(ctx);
    other_id = Script_EvalInt(ctx);
    mode = (u32)Script_EvalInt(ctx);
    Entity_AttachTo(entity_id, other_id, mode);
    return 0;
}
