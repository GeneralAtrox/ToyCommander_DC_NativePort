#include "game.h"

/* Script op: fires a weapon from an entity. The four operands are read in script order (entity, weapon, point,
 * level), which is not the order Entity_FireWeapon takes them in (level before point). No target is given. */
s32 ScriptOp_FireWeapon(ScriptCtx *ctx)
{
    s32 entity_id;
    s32 weapon_id;
    s32 point;
    s32 level;

    entity_id = Script_EvalInt(ctx);
    weapon_id = Script_EvalInt(ctx);
    point = Script_EvalInt(ctx);
    level = Script_EvalInt(ctx);
    Entity_FireWeapon(entity_id, weapon_id, level, point, 0);
    return 0;
}
