#include "game.h"

/* Evaluates the script's entity argument and detaches that entity. */
s32 ScriptOp_Detach(ScriptCtx *ctx)
{
    s32 entity_id;

    entity_id = Script_EvalInt(ctx);
    Entity_Detach(entity_id);
    return 0;
}
