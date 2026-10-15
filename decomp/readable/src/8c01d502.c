#include "game.h"

/* Reads six script expressions in order: the AngleLimits address, then the five values of AngleLimits_SetSecond.
 * Each read is a separate statement so the evaluation order is fixed. */
s32 ScriptOp_SetAngleLimitSecond(ScriptCtx *ctx)
{
    u32 limits_addr;
    s32 value_a;
    s32 value_b;
    s32 from;
    s32 to;
    s32 value_c;

    limits_addr = (u32)Script_EvalInt(ctx);
    value_a = Script_EvalInt(ctx);
    value_b = Script_EvalInt(ctx);
    from = Script_EvalInt(ctx);
    to = Script_EvalInt(ctx);
    value_c = Script_EvalInt(ctx);

    AngleLimits_SetSecond((AngleLimits *)(uintptr_t)limits_addr, value_a, value_b, from, to, value_c);

    return 0;
}
