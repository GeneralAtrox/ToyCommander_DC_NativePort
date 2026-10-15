#include "game.h"

/* Script switch op: reads its selector as an int or a float (opcode 196 means int), then returns whether the
 * chosen case answered 1. */
s32 ScriptOp_Switch(ScriptCtx *ctx, s32 slot)
{
    s32 selected;

    if ((s16)ScriptCtx_ReadS16(ctx) == 196) {
        s32 value = Script_EvalInt(ctx);

        selected = Script_SwitchInt(ctx, value, slot);
    } else {
        f32 value = Script_EvalFloat(ctx);

        selected = Script_SwitchFloat(ctx, value, slot);
    }
    return (u8)selected == 1;
}
