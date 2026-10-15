#include "game.h"

/* Evaluates the entity id and the sound id from the script, then plays the sound on that entity. */
s32 ScriptOp_PlaySound(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 sound;

    entity_id = Script_EvalInt(ctx);
    sound = Script_EvalInt(ctx);
    Entity_PlaySound(entity_id, sound);
    return 0;
}
