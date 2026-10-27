#include "game.h"

/* Scans path_id's track script for a TRACK_OP_LABEL whose int operand is label. Returns the label's byte offset from
 * the script start, or -1 when the track ends or an unknown opcode is reached. One ScriptCtx carries the position
 * through the scan: each operand read moves it past the operand. */
s32 Track_FindLabel(s32 path_id, s32 label)
{
    ScriptCtx ctx;
    const u8 *script;
    const u8 *op_pc;
    const u8 *op_addr;
    u16 opcode;

    script = (const u8 *)g_world->scripts[path_id - 1];
    ctx.pc = script;
    for (;;) {
        op_pc = ctx.pc;
        op_addr = op_pc + ((uintptr_t)op_pc & 1u); /* opcodes are 2-byte aligned */
        opcode = *(const u16 *)op_addr;
        ctx.pc = op_addr + 2;

        if (opcode == TRACK_OP_END) {
            return -1;
        }
        if (opcode == TRACK_OP_LABEL) {
            if (Script_ReadIntConst(&ctx) == label) {
                return (s32)(op_pc - script);
            }
            continue;
        }
        if (opcode == TRACK_OP_SPEED) {
            Script_ReadFloatConst(&ctx);
            continue;
        }
        if (opcode == TRACK_OP_LOCATOR || opcode == TRACK_OP_JUMP) {
            Script_ReadIntConst(&ctx);
            continue;
        }
        return -1;
    }
}
