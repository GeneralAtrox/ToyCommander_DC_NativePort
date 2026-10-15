#include "game.h"

/* Takes event A for the current entity: the key is the value of the script expression,
 * and the result is whatever EntityEvent_TakeA returns. */
s32 ScriptOp_TakeEventA(ScriptCtx *ctx)
{
    s32 key;
    s32 entity_id;

    key = Script_EvalInt(ctx);
    entity_id = g_currentEntityId;
    return EntityEvent_TakeA(entity_id, key);
}
