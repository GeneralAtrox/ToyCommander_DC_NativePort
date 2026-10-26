#include "game.h"

/* A float op handler as the original calls it: the context goes in both r4 and r5. */
typedef f32 (*ScriptFloatOpCall)(ScriptCtx *ctx, ScriptCtx *ctx_again);

/* Evaluates the float expression at ctx->pc: reads its opcode and calls the handler for it. */
f32 Script_EvalFloat(ScriptCtx *ctx)
{
    const u8 *pc;
    s32 opcode;
    ScriptFloatOpCall handler;

    /* Opcodes are 2-byte aligned, so an odd pc is rounded up. */
    pc = ctx->pc;
    if ((uintptr_t)pc & 1) {
        pc += 1;
    }

    opcode = (s16)*(const u16 *)pc;
    ctx->pc = pc + 2;

    handler = (ScriptFloatOpCall)g_scriptFloatOps[opcode - SCRIPT_OP_BASE];
    return handler(ctx, ctx);
}
