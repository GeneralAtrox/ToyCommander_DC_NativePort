#include "game.h"

/* Script op: fires a weapon from the entity the script runs for. Its four operands are evaluated in order:
 * the target entity reference, the weapon id, the point (third operand) and the level (fourth operand). */
s32 ScriptOp_SelfFireWeapon(ScriptCtx *ctx)
{
    s32 target_id;
    s32 weapon_id;
    s32 point;
    s32 level;

    target_id = Script_EvalInt(ctx);
    weapon_id = Script_EvalInt(ctx);
    point = Script_EvalInt(ctx);
    level = Script_EvalInt(ctx);

    Self_FireWeapon((const EntityRef *)(uintptr_t)(u32)target_id, weapon_id, level, point);

    return 0;
}
