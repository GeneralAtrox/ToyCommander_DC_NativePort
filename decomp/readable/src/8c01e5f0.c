#include "game.h"

/* Binds an animation to a menu slot; both operands are script expressions, evaluated in order. */
s32 ScriptOp_BindAnim(ScriptCtx *ctx)
{
    s32 anim_id;
    s32 slot;

    anim_id = Script_EvalInt(ctx);
    slot = Script_EvalInt(ctx);
    Menu_BindAnim(anim_id, slot);
    return 0;
}
