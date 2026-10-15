#include "game.h"

/* Walks path path_id's script and returns the byte offset of the first TRACK_OP_LABEL whose
 * int operand equals label; -1 at TRACK_OP_END or at an opcode the walker does not know. */
s32 Track_FindLabel(s32 path_id, s32 label)
{
    GameWorld *world = g_world;
    const u16 **scripts = world->scripts;
    const u8 *script = (const u8 *)scripts[path_id - 1];
    const u8 *pc = script;
    ScriptCtx ctx;

    for (;;) {
        const u8 *opcode_pc = pc;
        const u16 *opcode = (const u16 *)(((uintptr_t)pc + 1u) & ~(uintptr_t)1u);
        s32 op = (s16)*opcode;

        pc = (const u8 *)(opcode + 1);
        if (op == TRACK_OP_END) {
            return -1;
        }
        if (op == TRACK_OP_LABEL) {
            ctx.pc = pc;
            if (Script_ReadIntConst(&ctx) == label) {
                return (s32)(opcode_pc - script);
            }
            continue;
        }
        if (op == TRACK_OP_SPEED) {
            ctx.pc = pc;
            (void)Script_ReadFloatConst(&ctx);
            continue;
        }
        if (op == TRACK_OP_LOCATOR || op == TRACK_OP_JUMP) {
            ctx.pc = pc;
            (void)Script_ReadIntConst(&ctx);
            continue;
        }
        return -1;
    }
}
