#include "game.h"

/* Reads the opcode at ctx->pc (aligned up to 2 bytes), advances past it, and tail-calls its integer handler. */
s32 Script_EvalInt(ScriptCtx *ctx)
{
    const u8 *opcode_addr;
    s16 op;
    ScriptIntOp handler;

    opcode_addr = (const u8 *)(((uintptr_t)ctx->pc + 1) & ~(uintptr_t)1);
    op = *(const s16 *)opcode_addr;
    ctx->pc = opcode_addr + 2;
    handler = g_scriptIntOps[op - SCRIPT_OP_BASE];
    return handler(ctx);
}
