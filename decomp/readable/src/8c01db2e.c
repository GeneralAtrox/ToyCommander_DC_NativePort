#include "game.h"

/* Spawns an object from a script: evaluates its five integer operands in order, then calls
 * Entity_SpawnObject with them. */
s32 ScriptOp_SpawnObject(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 mesh_id;
    s32 res_id;
    s32 count;
    s32 value;

    entity_id = Script_EvalInt(ctx);
    mesh_id = Script_EvalInt(ctx);
    res_id = Script_EvalInt(ctx);
    count = Script_EvalInt(ctx);
    value = Script_EvalInt(ctx);
    Entity_SpawnObject(entity_id, mesh_id, res_id, count, (u32)value);
    return 0;
}
