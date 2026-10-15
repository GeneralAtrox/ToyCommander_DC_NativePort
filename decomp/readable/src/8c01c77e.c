#include "game.h"

/* Evaluates two script integer operands in order and starts a locator sound that follows its locator. */
s32 ScriptOp_LocatorPlaySoundFollow(ScriptCtx *ctx)
{
    s32 locator_id;
    s32 sound;

    locator_id = Script_EvalInt(ctx);
    sound = Script_EvalInt(ctx);
    return Locator_PlaySoundFollow(locator_id, sound);
}
