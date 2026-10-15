#include "game.h"

/* Reads the entity id and the new value from the script, then stores the value in the entity's value158 field. */
s32 ScriptOp_SetValue158(ScriptCtx *ctx)
{
    s32 entityId;
    s32 value;

    entityId = Script_EvalInt(ctx);
    value = Script_EvalInt(ctx);
    Entity_SetValue158(entityId, (u32)value);
    return 0;
}
