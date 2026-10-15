#include "game.h"

/* Script op: sets the distance between two entities. Both ids are evaluated as ints, then the distance as a float. */
s32 ScriptOp_SetDistanceFrom(ScriptCtx *ctx)
{
    s32 first_id = Script_EvalInt(ctx);
    s32 second_id = Script_EvalInt(ctx);
    f32 distance = Script_EvalFloat(ctx);

    Entity_SetDistanceFrom(first_id, second_id, distance);
    return 0;
}
