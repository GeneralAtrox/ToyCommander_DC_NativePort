#include "game.h"

/* Script op: evaluates the locator, mesh, resource and count operands and the value (in that order),
 * then spawns the object at the locator. */
s32 ScriptOp_SpawnObjectAtLocator(ScriptCtx *ctx)
{
    s32 locator_id = Script_EvalInt(ctx);
    s32 mesh_id = Script_EvalInt(ctx);
    s32 res_id = Script_EvalInt(ctx);
    s32 count = Script_EvalInt(ctx);
    u32 value = (u32)Script_EvalInt(ctx);

    Locator_SpawnObject(locator_id, mesh_id, res_id, count, value);
    return 0;
}
