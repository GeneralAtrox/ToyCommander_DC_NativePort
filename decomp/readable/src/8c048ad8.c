#include "game.h"

/* Runs the track script path_id from pc. Labels and speeds are read and skipped, jumps move within the script.
 * At a locator the locator's transform is copied to out and the pc after it is returned; at the end of the track
 * or an unknown op, NULL. */
const u8 *Track_NextLocator(Transform *out, s32 path_id, const u8 *pc)
{
    GameWorld *world = g_world;
    const u8 *script = (const u8 *)world->scripts[path_id - 1];
    ScriptCtx ctx;
    s32 locator_id;
    s32 offset;
    Transform *locator;
    s16 op;

    ctx.pc = pc;
    for (;;) {
        if ((uintptr_t)ctx.pc & 1u) {
            ctx.pc += 1;
        }
        op = *(const s16 *)ctx.pc;
        ctx.pc += 2;

        if (op == TRACK_OP_END) {
            return 0;
        }
        if (op == TRACK_OP_LABEL) {
            Script_ReadIntConst(&ctx);
        } else if (op == TRACK_OP_SPEED) {
            Script_ReadFloatConst(&ctx);
        } else if (op == TRACK_OP_LOCATOR) {
            locator_id = Script_ReadIntConst(&ctx);
            locator = World_GetLocator(locator_id);
            *out = *locator;
            return ctx.pc;
        } else if (op == TRACK_OP_JUMP) {
            offset = Script_ReadIntConst(&ctx);
            ctx.pc = script + offset;
        } else {
            return 0;
        }
    }
}
