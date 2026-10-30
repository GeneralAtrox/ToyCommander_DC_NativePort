#include "game.h"

typedef s32 (*ScriptIntOp2)(ScriptCtx *ctx, ScriptCtx *ctx_again);

/* Reads the opcode at ctx->pc (aligned up to 2 bytes), advances past it, and tail-calls its integer handler. */
s32 Script_EvalInt(ScriptCtx *ctx)
{
    const u8 *opcode_addr;
    s16 op;
    ScriptIntOp2 handler;

    opcode_addr = (const u8 *)(((uintptr_t)ctx->pc + 1) & ~(uintptr_t)1);
    op = *(const s16 *)opcode_addr;
    ctx->pc = opcode_addr + 2;
    /* the original leaves ctx in r5 as well as r4 */
    handler = (ScriptIntOp2)g_scriptIntOps[op - SCRIPT_OP_BASE];
    return handler(ctx, ctx);
}
