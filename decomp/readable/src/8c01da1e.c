#include "game.h"

/* Evaluates the entity id, then the asleep flag, and puts the entity to sleep or wakes it. */
s32 ScriptOp_SetBodyAsleep(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);
    s32 asleep = Script_EvalInt(ctx);

    Entity_SetBodyAsleep(entity_id, asleep);
    return 0;
}
