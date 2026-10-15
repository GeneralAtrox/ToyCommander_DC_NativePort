#include "game.h"

/* Reads the entity id and the flag value from the script, then sets the entity's flag 200. */
s32 ScriptOp_SetFlag200(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 on;

    entity_id = Script_EvalInt(ctx);
    on = Script_EvalInt(ctx);
    Entity_SetFlag200(entity_id, on);
    return 0;
}
