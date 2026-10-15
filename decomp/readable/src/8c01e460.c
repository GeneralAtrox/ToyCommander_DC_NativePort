#include "game.h"

/* Script op: reads two int operands (the entity id, then the id of the entity to link to) and links them. */
s32 ScriptOp_SetLink(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 other_id;

    entity_id = Script_EvalInt(ctx);
    other_id = Script_EvalInt(ctx);
    Entity_SetLink(entity_id, other_id);
    return 0;
}
