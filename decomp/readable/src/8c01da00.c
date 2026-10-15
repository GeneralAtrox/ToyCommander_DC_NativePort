#include "game.h"

/* Evaluates the entity id and the on/off flag from the script, then sets the entity's blocking state. */
s32 ScriptOp_SetBlocking(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 on;

    entity_id = Script_EvalInt(ctx);
    on = Script_EvalInt(ctx);
    Entity_SetBlocking(entity_id, on);
    return 0;
}
