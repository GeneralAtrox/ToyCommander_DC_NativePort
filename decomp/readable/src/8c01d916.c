#include "game.h"

/* Script op: evaluates a locator id and a sound id from the script, then plays the sound on that locator. */
s32 ScriptOp_LocatorPlaySound(ScriptCtx *ctx)
{
    s32 locator_id;
    s32 sound;

    locator_id = Script_EvalInt(ctx);
    sound = Script_EvalInt(ctx);
    Locator_PlaySound(locator_id, sound);
    return 0;
}
