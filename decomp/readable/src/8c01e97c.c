#include "game.h"

/* Runs script statements from pc until one returns 1. Each statement starts with a 16-bit
 * opcode that indexes g_scriptStmtOps. */
s32 Script_Run(const u8 *pc, s32 slot)
{
    ScriptCtx ctx;
    s32 stmtIndex;
    s32 result;

    ctx.pc = pc;
    do {
        stmtIndex = (s16)ScriptCtx_ReadS16(&ctx);
        result = g_scriptStmtOps[stmtIndex](&ctx, slot);
    } while (result != 1);
    return 1;
}
