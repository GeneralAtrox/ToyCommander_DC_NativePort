#include "game.h"

/* Script op: evaluates an entity id and a flag value from the script, then sets the entity's 0x800000 flag. */
s32 ScriptOp_SetFlag800000(ScriptCtx *ctx)
{
    s32 entityId;
    s32 on;

    entityId = Script_EvalInt(ctx);
    on = Script_EvalInt(ctx);
    Entity_SetFlag800000(entityId, on);
    return 0;
}
