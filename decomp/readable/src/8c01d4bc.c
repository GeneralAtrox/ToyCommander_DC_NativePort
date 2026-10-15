#include "game.h"

/* Reads six integer operands from the script and applies them as the first angle limit. */
s32 ScriptOp_SetAngleLimitFirst(ScriptCtx *ctx)
{
    s32 limits_addr;
    s32 value_a;
    s32 value_b;
    s32 from;
    s32 to;
    s32 value_c;

    limits_addr = Script_EvalInt(ctx);
    value_a = Script_EvalInt(ctx);
    value_b = Script_EvalInt(ctx);
    from = Script_EvalInt(ctx);
    to = Script_EvalInt(ctx);
    value_c = Script_EvalInt(ctx);

    AngleLimits_SetFirst((AngleLimits *)(uintptr_t)(u32)limits_addr, value_a, value_b, from, to, value_c);

    return 0;
}
