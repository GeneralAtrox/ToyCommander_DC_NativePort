#include "game.h"

/* Evaluates the four operands of a menu item script op (in order) and sets that menu item. */
s32 ScriptOp_SetMenuItem(ScriptCtx *ctx)
{
    s32 index;
    s32 text_id;
    s32 entity_id;
    s32 anim_id;

    index = Script_EvalInt(ctx);
    text_id = Script_EvalInt(ctx);
    entity_id = Script_EvalInt(ctx);
    anim_id = Script_EvalInt(ctx);
    Menu_SetItem(index, text_id, entity_id, anim_id);
    return 0;
}
