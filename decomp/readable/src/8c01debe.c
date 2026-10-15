#include "game.h"

/* Evaluates the entity id and the value from the script, then sets that entity's value 150. */
s32 ScriptOp_SetValue150(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 value;

    entity_id = Script_EvalInt(ctx);
    value = Script_EvalInt(ctx);
    Entity_SetValue150(entity_id, (u32)value);
    return 0;
}
