#include "game.h"

/* Caches the sound whose id and key are the first two integer operands of the script. */
s32 ScriptOp_CacheSound(ScriptCtx *ctx)
{
    s32 sound_id;
    s32 key;

    sound_id = Script_EvalInt(ctx);
    key = Script_EvalInt(ctx);
    Sound_CacheDef(sound_id, key);
    return 0;
}
