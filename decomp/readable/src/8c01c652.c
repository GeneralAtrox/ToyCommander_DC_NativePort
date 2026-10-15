#include "game.h"

/* Takes the event B of the current entity, keyed by the script's evaluated integer.
 * Returns -1 when the key evaluates to 0. */
s32 ScriptOp_TakeEventB(ScriptCtx *ctx)
{
    s32 key;

    key = Script_EvalInt(ctx);
    if (key == 0) {
        return -1;
    }
    return EntityEvent_TakeB(g_currentEntityId, key);
}
