#include "game.h"

/* Script op: evaluates two int operands (entity, source entity) and sets the entity's snap rotation from the other. */
s32 ScriptOp_SetSnapRotFrom(ScriptCtx *ctx)
{
    s32 id;
    s32 from_id;

    id = Script_EvalInt(ctx);
    from_id = Script_EvalInt(ctx);
    Entity_SetSnapRotFrom(id, from_id);
    return 0;
}
