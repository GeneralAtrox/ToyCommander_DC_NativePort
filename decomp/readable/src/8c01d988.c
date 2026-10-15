#include "game.h"

/* Evaluates two integer operands from the script (entity id, then player) and
 * makes the entity the camera for that player. */
s32 ScriptOp_UseCameraEntity(ScriptCtx *ctx)
{
    s32 entityId;
    s32 player;

    entityId = Script_EvalInt(ctx);
    player = Script_EvalInt(ctx);
    Viewport_UseCameraEntity(entityId, player);
    return 0;
}
