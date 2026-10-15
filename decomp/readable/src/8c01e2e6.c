#include "game.h"

/* Reads the six operands of a level record in script order and stores the record. */
s32 ScriptOp_SetupRecord(ScriptCtx *ctx)
{
    s32 group;
    s32 index;
    s32 value_00;
    s32 value_04;
    s32 icon_id;
    s32 par_time;

    group = Script_EvalInt(ctx);
    index = Script_EvalInt(ctx);
    value_00 = Script_EvalInt(ctx);
    value_04 = Script_EvalInt(ctx);
    icon_id = Script_EvalInt(ctx);
    par_time = Script_EvalInt(ctx);

    Record_Setup(group, index, value_00, value_04, icon_id, par_time);
    return 0;
}
