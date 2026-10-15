#include "game.h"

/* Address of the variable a script names: kind 167 an entity extension field, 168 an entity variable, 170 a
 * world global. Other kinds have no target and give NULL. */
static u8 *SubAssign_GetTarget(ScriptCtx *ctx, s32 kind)
{
    s32 entity_id;
    s32 offset;

    if (kind == 167) {
        entity_id = Script_EvalInt(ctx);
        offset = Script_EvalInt(ctx);
        return Entity_GetExtField(entity_id, offset);
    }
    if (kind == 168) {
        entity_id = Script_EvalInt(ctx);
        offset = Script_EvalInt(ctx);
        return Entity_GetVar(entity_id, offset);
    }
    if (kind == 170) {
        offset = Script_EvalInt(ctx);
        return World_GetGlobalVar(offset);
    }
    return NULL;
}

/* Script op "target -= amount". The first word says whether the target is an integer (196) or a float. */
s32 ScriptOp_SubAssign(ScriptCtx *ctx)
{
    s32 is_int;
    s32 kind;
    u8 *target;

    is_int = (s16)ScriptCtx_ReadS16(ctx) == 196;
    kind = (s16)ScriptCtx_ReadS16(ctx);
    target = SubAssign_GetTarget(ctx, kind);

    if (is_int) {
        s32 amount = Script_EvalInt(ctx);

        *(s32 *)target -= amount;
    } else {
        f32 amount = Script_EvalFloat(ctx);

        *(f32 *)target -= amount;
    }
    return 0;
}
