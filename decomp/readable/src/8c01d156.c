#include "game.h"

/* Finds the variable an assignment writes: an entity's ext field, an entity variable or a world global.
 * Returns NULL for any other place kind. */
static u8 *DivAssign_FindTarget(ScriptCtx *ctx, s16 place)
{
    s32 entity_id;
    s32 offset;

    if (place == SCRIPT_SOURCE_EXT) {
        entity_id = Script_EvalInt(ctx);
        offset = Script_EvalInt(ctx);
        return Entity_GetExtField(entity_id, offset);
    }
    if (place == SCRIPT_OP_ENTITY_VAR) {
        entity_id = Script_EvalInt(ctx);
        offset = Script_EvalInt(ctx);
        return Entity_GetVar(entity_id, offset);
    }
    if (place == SCRIPT_OP_GLOBAL_VAR) {
        offset = Script_EvalInt(ctx);
        return World_GetGlobalVar(offset);
    }
    return NULL;
}

/* Script op "divide and assign": target /= expr, with an integer or a float target. */
s32 ScriptOp_DivAssign(ScriptCtx *ctx)
{
    s16 var_type;
    s16 place;
    u8 *target;

    var_type = (s16)ScriptCtx_ReadS16(ctx);
    place = (s16)ScriptCtx_ReadS16(ctx);
    target = DivAssign_FindTarget(ctx, place);

    /* 196 (0xc4): the target is an integer. */
    if (var_type == 196) {
        s32 divisor = Script_EvalInt(ctx);
        s32 *var = (s32 *)target;

        *var = Shc_DivS32(divisor, *var);
    } else {
        f32 divisor = Script_EvalFloat(ctx);
        f32 *var = (f32 *)target;

        *var = *var / divisor;
    }
    return 0;
}
