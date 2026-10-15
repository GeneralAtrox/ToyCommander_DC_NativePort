#include "game.h"

/* Reads five script expressions and binds them as the menu body ids and animations. */
s32 ScriptOp_BindMenuBodies(ScriptCtx *ctx)
{
    s32 id0;
    s32 id1;
    s32 id2;
    s32 anim_a;
    s32 anim_b;

    id0 = Script_EvalInt(ctx);
    id1 = Script_EvalInt(ctx);
    id2 = Script_EvalInt(ctx);
    anim_a = Script_EvalInt(ctx);
    anim_b = Script_EvalInt(ctx);

    Menu_BindBodies(id0, id1, id2, anim_a, anim_b);

    return 0;
}
