#include "game.h"

/* Script op: evaluates two integer operands (entity id, then sound) and plays the sound on that entity. */
s32 ScriptOp_PlaySoundFollow(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 sound;

    entity_id = Script_EvalInt(ctx);
    sound = Script_EvalInt(ctx);
    Entity_PlaySoundFollow(entity_id, sound);
    return 0;
}
