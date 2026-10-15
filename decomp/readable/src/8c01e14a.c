#include "game.h"

/* Script op: evaluates the float operand and sets the CD-DA volume to it. */
s32 ScriptOp_SetCdVolume(ScriptCtx *ctx)
{
    f32 volume = Script_EvalFloat(ctx);

    Cdda_SetVolumeF(volume);
    return 0;
}
