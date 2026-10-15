#include "game.h"

/* Evaluates the entity id, then the motion kind, both from the script; starts that motion on the entity. */
s32 ScriptOp_StartMotionByKind(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 script_id;

    entity_id = Script_EvalInt(ctx);
    script_id = Script_EvalInt(ctx);
    Entity_StartMotionByKind(entity_id, script_id);
    return 0;
}
