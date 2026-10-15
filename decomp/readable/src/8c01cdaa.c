#include "game.h"

/* Reads the next script opcode (aligned up to 2 bytes) and advances ctx past it. */
static u16 ReadScriptOp(ScriptCtx *ctx)
{
    const u16 *op = (const u16 *)(uintptr_t)Math_AlignUp2((u32)(uintptr_t)ctx->pc);

    ctx->pc = (const u8 *)(op + 1);
    return *op;
}

/* Assignment: the first opcode says whether the target is an int (196) or a float; the second selects the
   target address: an entity's ext field or var, a global var, or else the sh4 register pointer (r10 for int,
   r9 for float). The value expression follows the two opcodes. */
s32 ScriptOp_Assign(ScriptCtx *ctx)
{
    s16 store_op;
    s16 addr_op;
    s32 is_int;
    u8 *dst;

    store_op = (s16)ReadScriptOp(ctx);
    addr_op = (s16)ReadScriptOp(ctx);
    is_int = (store_op == 196);

    if (addr_op == 167 || addr_op == 168) {
        s32 entity_id;
        s32 offset;

        entity_id = Script_EvalInt(ctx);
        offset = Script_EvalInt(ctx);
        if (addr_op == 167) {
            dst = Entity_GetExtField(entity_id, offset);
        } else {
            dst = Entity_GetVar(entity_id, offset);
        }
    } else if (addr_op == 170) {
        s32 offset;

        offset = Script_EvalInt(ctx);
        dst = World_GetGlobalVar(offset);
    } else if (is_int) {
        dst = (u8 *)(uintptr_t)sh4_r(10);
    } else {
        dst = (u8 *)(uintptr_t)sh4_r(9);
    }

    if (is_int) {
        s32 value;

        value = Script_EvalInt(ctx);
        *(s32 *)dst = value;
    } else {
        f32 value;

        value = Script_EvalFloat(ctx);
        *(f32 *)dst = value;
    }

    return 0;
}
