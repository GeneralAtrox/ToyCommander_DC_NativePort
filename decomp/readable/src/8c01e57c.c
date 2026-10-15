#include "game.h"

/* Script op: evaluates the mesh id and the two animation ids of the main model, then binds them. */
s32 ScriptOp_BindMainModel(ScriptCtx *ctx)
{
    s32 mesh_id;
    s32 anim_a_id;
    s32 anim_b_id;

    mesh_id = Script_EvalInt(ctx);
    anim_a_id = Script_EvalInt(ctx);
    anim_b_id = Script_EvalInt(ctx);
    Menu_BindMainModel(mesh_id, anim_a_id, anim_b_id);
    return 0;
}
