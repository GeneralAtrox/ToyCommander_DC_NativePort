#include "game.h"

/* Script op: evaluates the mesh id and slot operands, in that order, and binds the mesh to the slot. */
s32 ScriptOp_BindMesh(ScriptCtx *ctx)
{
    s32 mesh_id;
    s32 slot;

    mesh_id = Script_EvalInt(ctx);
    slot = Script_EvalInt(ctx);
    Menu_BindMesh(mesh_id, slot);
    return 0;
}
