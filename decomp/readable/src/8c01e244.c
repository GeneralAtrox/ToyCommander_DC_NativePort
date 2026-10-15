#include "game.h"

/* Explodes a locator: evaluates the locator id, radius, damage and force from the script expression stream. */
s32 ScriptOp_ExplodeLocator(ScriptCtx *ctx)
{
    s32 locator_id;
    f32 radius;
    s32 damage;
    f32 force;

    locator_id = Script_EvalInt(ctx);
    radius = Script_EvalFloat(ctx);
    damage = Script_EvalInt(ctx);
    force = Script_EvalFloat(ctx);
    Locator_Explode(locator_id, damage, radius, force);
    return 0;
}
