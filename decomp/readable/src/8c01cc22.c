#include "game.h"

/* Rounds an address up to a multiple of 2 (script opcodes are 2-byte aligned). */
static const u8 *Script_AlignUp2(const u8 *pc)
{
    return (const u8 *)(((uintptr_t)pc + 1) & ~(uintptr_t)1);
}

/* Rounds an address up to a multiple of 4 (the skip word of a case is 4-byte aligned). */
static const u8 *Script_AlignUp4(const u8 *pc)
{
    return (const u8 *)(((uintptr_t)pc + 3) & ~(uintptr_t)3);
}

/* Calls the case test at table index. The original call also sets r5, r6 and r7 (-2, the case tag, 0), so the
 * test is called through a type that takes them. */
static s32 Script_CallCaseTest(s32 index, ScriptCtx *ctx, f32 value)
{
    s32 (*test)(ScriptCtx *, u32, u32, f32, u32) =
        (s32 (*)(ScriptCtx *, u32, u32, f32, u32))g_scriptCaseFloatOps[index];

    return test(ctx, 0xFFFFFFFEU, SCRIPT_TAG_CASE, value, 0U);
}

/* Runs a float switch. The script has a case tag, then a 4-byte aligned word holding the offset past the case
 * body, then the case opcode. The handler for that opcode tests value: when it fails, the script jumps past the
 * body; when it passes, the body runs as a script and a result of 1 ends the switch. */
s32 Script_SwitchFloat(ScriptCtx *ctx, f32 value, s32 slot)
{
    for (;;) {
        const u8 *tag = Script_AlignUp2(ctx->pc);
        const u8 *skipWord;
        const u8 *caseOpPc;
        s16 caseOp;

        ctx->pc = tag + 2;
        if (*(const s16 *)tag != SCRIPT_TAG_CASE) {
            ctx->pc = tag;
            return 0;
        }

        skipWord = Script_AlignUp4(ctx->pc);
        caseOpPc = skipWord + 4;
        caseOp = *(const s16 *)caseOpPc;
        ctx->pc = caseOpPc + 2;

        if (Script_CallCaseTest(caseOp - SCRIPT_CASE_OP_BASE, ctx, value) == 0) {
            ctx->pc = skipWord + *(const s32 *)skipWord;
            continue;
        }
        if (Script_Run(ctx->pc, slot) == 1) {
            return 1;
        }
    }
}
