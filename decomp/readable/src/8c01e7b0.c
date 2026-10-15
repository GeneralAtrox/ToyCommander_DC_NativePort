#include "game.h"

/* Evaluates an entity id (int expression) and a value (float expression) from the script,
 * then stores the value in that entity's 0x15C variable. */
s32 ScriptOp_SetValue15C(ScriptCtx *ctx)
{
    s32 entityId;
    f32 value;

    entityId = Script_EvalInt(ctx);
    value = Script_EvalFloat(ctx);
    Entity_SetValue15C(entityId, value);
    return 0;
}
