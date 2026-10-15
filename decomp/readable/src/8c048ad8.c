#include "game.h"

/* Rounds a script cursor up to the next 2-byte boundary: opcodes are 16-bit and 2-byte aligned. */
static const s16 *Script_OpcodeAt(const u8 *cur)
{
    uintptr_t addr = ((uintptr_t)cur + 1u) & ~(uintptr_t)1u;

    return (const s16 *)addr;
}

/* Runs the track script path_id from pc until it reaches a locator. Copies that locator's transform to out and
 * returns the cursor just after the locator opcode; returns 0 when the track ends or an unknown opcode is met.
 * The operand readers are called without a context (0), as the raw code does. */
const u8 *Track_NextLocator(Transform *out, s32 path_id, const u8 *pc)
{
    GameWorld *world = g_world;
    const u8 *script = (const u8 *)world->scripts[path_id - 1];
    const u8 *cur = pc;

    for (;;) {
        const s16 *op = Script_OpcodeAt(cur);
        s32 opcode = *op;

        cur = (const u8 *)op + 2;
        if (opcode == TRACK_OP_END) {
            return 0;
        }
        if (opcode == TRACK_OP_LABEL) {
            (void)Script_ReadIntConst(0);
            continue;
        }
        if (opcode == TRACK_OP_SPEED) {
            (void)Script_ReadFloatConst(0);
            continue;
        }
        if (opcode == TRACK_OP_LOCATOR) {
            s32 locator_id = Script_ReadIntConst(0);
            Transform *locator = World_GetLocator(locator_id);

            *out = *locator;
            return cur;
        }
        if (opcode == TRACK_OP_JUMP) {
            s32 offset = Script_ReadIntConst(0);

            cur = script + offset;
            continue;
        }
        return 0;
    }
}
