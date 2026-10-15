#include "game.h"

/* Script op: place += value. The first operand is the type of the place (0xc4: 32-bit integer, otherwise float);
 * the second names the place: an entity's ext field, an entity variable, or a world global variable. */
s32 ScriptOp_AddAssign(ScriptCtx *ctx)
{
    s16 type_op;
    s16 place_op;
    s32 entity_id;
    s32 offset;
    u8 *place = NULL;

    type_op = (s16)ScriptCtx_ReadS16(ctx);
    place_op = (s16)ScriptCtx_ReadS16(ctx);

    if (place_op == 0xa7) {
        entity_id = Script_EvalInt(ctx);
        offset = Script_EvalInt(ctx);
        place = Entity_GetExtField(entity_id, offset);
    } else if (place_op == SCRIPT_OP_ENTITY_VAR) {
        entity_id = Script_EvalInt(ctx);
        offset = Script_EvalInt(ctx);
        place = Entity_GetVar(entity_id, offset);
    } else if (place_op == SCRIPT_OP_GLOBAL_VAR) {
        offset = Script_EvalInt(ctx);
        place = World_GetGlobalVar(offset);
    }

    if (type_op == 0xc4) {
        u32 amount = (u32)Script_EvalInt(ctx);
        u32 *counter = (u32 *)place;

        *counter += amount;
    } else {
        f32 amount = Script_EvalFloat(ctx);
        f32 *value = (f32 *)place;

        *value = *value + amount;
    }

    return 0;
}
