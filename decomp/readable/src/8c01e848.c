#include "game.h"

/* Evaluates two int operands from the script (entity id, then snap source id) and snaps the first entity's
 * position to the second. */
s32 ScriptOp_SetSnapPosFrom(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 from_id;

    entity_id = Script_EvalInt(ctx);
    from_id = Script_EvalInt(ctx);
    Entity_SetSnapPosFrom(entity_id, from_id);
    return 0;
}
