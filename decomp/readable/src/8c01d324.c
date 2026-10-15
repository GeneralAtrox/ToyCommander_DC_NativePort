#include "game.h"

/* Reads the entity id and mesh id from the script, then sets the entity's mesh. */
s32 ScriptOp_SetMesh(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 mesh_id;

    entity_id = Script_EvalInt(ctx);
    mesh_id = Script_EvalInt(ctx);
    Entity_SetMesh(entity_id, mesh_id);
    return 0;
}
