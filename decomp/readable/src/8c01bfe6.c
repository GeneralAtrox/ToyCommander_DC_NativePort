#include "game.h"

/* Random value from rand() reduced modulo the count expression, returned as a float.
 * A count of 0 gives 0.0f without drawing a random number. */
f32 ScriptOp_RandomFloat(ScriptCtx *ctx)
{
    s32 count;
    s32 roll;
    s32 remainder;

    count = Script_EvalInt(ctx);
    if (count == 0) {
        return 0.0f;
    }

    roll = rand();
    remainder = (s32)Shc_ModS32(count, roll);
    return (f32)remainder;
}
