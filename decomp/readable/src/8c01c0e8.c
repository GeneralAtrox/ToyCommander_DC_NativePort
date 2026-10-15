#include "game.h"

/* Evaluates the float expression at ctx->pc: reads its opcode and calls the handler for it. */
f32 Script_EvalFloat(ScriptCtx *ctx)
{
    const u8 *pc;
    const u16 *opcode_addr;
    s32 opcode;

    /* Opcodes are 2-byte aligned, so an odd pc is rounded up. */
    pc = ctx->pc;
    if ((uintptr_t)pc & 1) {
        pc += 1;
    }

    opcode_addr = (const u16 *)pc;
    opcode = (s16)*opcode_addr;
    ctx->pc = pc + 2;

    return g_scriptFloatOps[opcode - SCRIPT_OP_BASE](ctx);
}
