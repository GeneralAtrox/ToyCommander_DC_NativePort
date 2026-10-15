#include "game.h"

/* Distance between two entities, both ids read from the script expression in order. */
f32 ScriptOp_EntityDistance(ScriptCtx *ctx)
{
    s32 id = Script_EvalInt(ctx);
    s32 other_id = Script_EvalInt(ctx);

    return Entity_DistanceTo(id, other_id);
}
