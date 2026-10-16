#include "game.h"

/* Script op: evaluates the entity id and the sound id (in that order), then plays the sound following the entity. */
s32 ScriptOp_PlaySoundFollow(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 sound;

    entity_id = Script_EvalInt(ctx);
    sound = Script_EvalInt(ctx);
    return Entity_PlaySoundFollow(entity_id, sound);
}
