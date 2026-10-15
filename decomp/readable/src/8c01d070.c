#include "game.h"

/* Resolves the variable a MulAssign statement names: an entity's ext field or var, or a world global. */
static u8 *ScriptOp_ResolveField(ScriptCtx *ctx, s16 source)
{
    s32 entity_id;
    s32 offset;
    s32 index;

    if (source == SCRIPT_OP_GLOBAL_VAR) {
        index = Script_EvalInt(ctx);
        return World_GetGlobalVar(index);
    }

    entity_id = Script_EvalInt(ctx);
    offset = Script_EvalInt(ctx);
    if (source == SCRIPT_SOURCE_EXT) {
        return Entity_GetExtField(entity_id, offset);
    }
    return Entity_GetVar(entity_id, offset);
}

/* Script statement "target *= factor": an int target when the type word is 0xc4, else a float target. */
s32 ScriptOp_MulAssign(ScriptCtx *ctx)
{
    u32 *int_target = (u32 *)(uintptr_t)sh4_r(10);
    f32 *float_target = (f32 *)(uintptr_t)sh4_r(9);
    s16 value_type;
    s16 source;

    value_type = (s16)ScriptCtx_ReadS16(ctx);
    source = (s16)ScriptCtx_ReadS16(ctx);

    if (source == SCRIPT_SOURCE_EXT || source == SCRIPT_SOURCE_VARS || source == SCRIPT_OP_GLOBAL_VAR) {
        u8 *field = ScriptOp_ResolveField(ctx, source);

        if (value_type == 0xc4) {
            int_target = (u32 *)field;
        } else {
            float_target = (f32 *)field;
        }
    }

    if (value_type == 0xc4) {
        s32 factor = Script_EvalInt(ctx);
        u32 value = *int_target;

        *int_target = (u32)factor * value;
    } else {
        f32 factor = Script_EvalFloat(ctx);
        f32 value = *float_target;

        *float_target = value * factor;
    }

    return 0;
}
