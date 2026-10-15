#include "game.h"

/* Spawns a locator effect. Both operands are script expressions read in order from ctx:
 * the locator id first, then the effect. */
s32 ScriptOp_LocatorSpawnEffect(ScriptCtx *ctx)
{
    s32 locator_id;
    s32 effect;

    locator_id = Script_EvalInt(ctx);
    effect = Script_EvalInt(ctx);
    Locator_SpawnEffect(locator_id, effect);
    return 0;
}
