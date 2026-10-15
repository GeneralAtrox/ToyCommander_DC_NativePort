#include "game.h"

/* Reads one float constant from a script. The opcode is 16-bit aligned: 0xb6 is followed by a float
 * (4-byte aligned), 0xa3 and 0xa6 stand for 0 and -1, and any other opcode gives 0. */
f32 Script_ReadFloatConst(ScriptCtx *ctx)
{
    const u8 *opcode_at;
    const u8 *value_at;
    s16 opcode;
    f32 value;

    opcode_at = (const u8 *)(((uintptr_t)ctx->pc + 1) & ~(uintptr_t)1);
    opcode = (s16)*(const u16 *)opcode_at;
    ctx->pc = opcode_at + 2;

    if (opcode == 182) {
        value_at = (const u8 *)(((uintptr_t)ctx->pc + 3) & ~(uintptr_t)3);
        ctx->pc = value_at;
        value = *(const f32 *)value_at;
        ctx->pc = value_at + 4;
        return value;
    }
    if (opcode == 163) {
        return 0.0f;
    }
    if (opcode == 166) {
        return -1.0f;
    }
    return 0.0f;
}
