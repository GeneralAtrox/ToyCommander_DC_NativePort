#include "game.h"

/* Script op: evaluates an entity id and a flag value, then sets the entity's
 * ENTITY_STATE_FLAG_10000000 bit to that value. Always returns 0. */
s32 ScriptOp_SetFlag10000000(ScriptCtx *ctx)
{
    s32 id;
    s32 on;

    id = Script_EvalInt(ctx);
    on = Script_EvalInt(ctx);
    Entity_SetFlag10000000(id, on);
    return 0;
}
