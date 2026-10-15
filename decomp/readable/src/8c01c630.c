#include "game.h"

/* Script op: true (non-zero) if the entity this script runs for (ENTITY_SELF) was shot by the
 * shooter given by the script expression operand. */
s32 ScriptOp_SelfWasShotBy(ScriptCtx *ctx)
{
    s32 shooter_id;

    shooter_id = Script_EvalInt(ctx);
    return Entity_WasShotBy(ENTITY_SELF, shooter_id);
}
