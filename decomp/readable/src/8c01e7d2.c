#include "game.h"

/* Evaluates the five operands of a FireWeapon script op, in order, and fires the weapon with them. */
s32 ScriptOp_FireWeaponEx(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 weapon_id;
    s32 point;
    s32 level;
    s32 target_id;

    entity_id = Script_EvalInt(ctx);
    weapon_id = Script_EvalInt(ctx);
    point = Script_EvalInt(ctx);
    level = Script_EvalInt(ctx);
    target_id = Script_EvalInt(ctx);

    Entity_FireWeapon(entity_id, weapon_id, level, point, target_id);
    return 0;
}
