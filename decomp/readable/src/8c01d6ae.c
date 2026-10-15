#include "game.h"

/* Resets an entity's rotation to the three angles that follow its id in the script. */
s32 ScriptOp_ResetRot(ScriptCtx *ctx)
{
    s32 entity_id = Script_EvalInt(ctx);
    s32 angle_x = Script_EvalInt(ctx);
    s32 angle_y = Script_EvalInt(ctx);
    s32 angle_z = Script_EvalInt(ctx);

    Entity_ResetRot(entity_id, angle_x, angle_y, angle_z);
    return 0;
}
