#include "game.h"

/* Runs a switch statement at ctx->pc. Each case has a comparator (from g_scriptCaseIntOps) applied to value. A
 * case that does not match is skipped by its skip word; the first matching case runs its statements with
 * Script_Run and returns 1 when they do. Returns 0 at the first opcode that is not a case. */
s32 Script_SwitchInt(ScriptCtx *ctx, s32 value, s32 slot)
{
    typedef s32 (*ScriptCaseCompareFn)(ScriptCtx *ctx, s32 value, s32 tag);

    for (;;) {
        uintptr_t tag_addr;
        uintptr_t skip_addr;
        s16 tag;
        s16 op;
        ScriptCaseCompareFn compare;

        tag_addr = ((uintptr_t)ctx->pc + 1) & ~(uintptr_t)1;
        tag = *(const s16 *)tag_addr;
        ctx->pc = (const u8 *)(tag_addr + 2);
        if (tag != SCRIPT_TAG_CASE) {
            ctx->pc = (const u8 *)tag_addr;
            return 0;
        }

        /* skip word: the first 4-aligned address after the tag; the comparator opcode follows it */
        skip_addr = (tag_addr + 5) & ~(uintptr_t)3;
        ctx->pc = (const u8 *)(skip_addr + 4);
        op = *(const s16 *)(skip_addr + 4);
        ctx->pc = (const u8 *)(skip_addr + 6);

        /* the comparator also receives the tag in its third argument register; it ignores it */
        compare = (ScriptCaseCompareFn)g_scriptCaseIntOps[op - SCRIPT_CASE_OP_BASE];
        if (compare(ctx, value, SCRIPT_TAG_CASE) == 0) {
            ctx->pc = (const u8 *)(skip_addr + *(const u32 *)skip_addr);
            continue;
        }

        if (Script_Run(ctx->pc, slot) == 1) {
            return 1;
        }
    }
}
