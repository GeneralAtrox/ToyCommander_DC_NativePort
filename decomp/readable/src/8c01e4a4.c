#include "game.h"

/* Sets an entity's attachment: the first expression is the entity id, the second the attach id. */
s32 ScriptOp_SetAttach(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);
    s32 attach_id = Script_EvalInt(ctx);

    Entity_SetAttach(entity_id, attach_id);
    return 0;
}
