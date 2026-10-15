#include "game.h"

/* Evaluates four script ids in order and binds the record's bodies to them. */
s32 ScriptOp_BindRecordBodies(ScriptCtx *ctx)
{
    s32 id0;
    s32 id1;
    s32 id2;
    s32 id3;

    id0 = Script_EvalInt(ctx);
    id1 = Script_EvalInt(ctx);
    id2 = Script_EvalInt(ctx);
    id3 = Script_EvalInt(ctx);
    Record_BindBodies(id0, id1, id2, id3);
    return 0;
}
