#include "game.h"

/* Updates the viewport's aim and lock-on for the followed unit: the main weapon's aim ray, the lock of a slot 1
 * weapon, or the predicted impact of a slot 2 weapon. Does nothing unless the unit has a targeting display and
 * the selected weapon slot holds a weapon. */
void Viewport_UpdateLockOn(Viewport *vp)
{
    Entity *followed;
    UnitExt *unit;
    UnitDef *def;
    const s32 *aim_points;
    WeaponSlot *main_slot;
    WeaponDef *main_def;
    f32 main_range;
    s32 main_hit;
    s32 weapon_index;
    WeaponSlot *slot;
    WeaponDef *slot_def;
    s32 level;
    f32 range;
    Entity *target;
    const s32 *launch_point;

    followed = vp->followed;
    unit = followed->ext.unit;
    def = unit->def;
    if (def == NULL) {
        return;
    }
    if ((def->flags & UNIT_DEF_TARGETING) == 0) {
        return;
    }
    aim_points = (const s32 *)def->value_64;

    main_slot = &unit->slots[0];
    main_def = main_slot->enabled;
    if (main_def != NULL && (main_def->flags & WEAPON_DEF_AIM_ICONS) != 0) {
        main_range = WeaponDef_GetRange(main_def, main_slot->level);
        main_hit = Entity_CastAimRay(followed, aim_points[0], NULL, &vp->main_aim_point, main_range);
        if (main_hit != 0) {
            vp->main_aim_color = 0xff00ff00u;
        } else {
            vp->main_aim_color = 0xffffff57u;
        }
    }

    weapon_index = unit->weapon;
    slot = &unit->slots[weapon_index];
    slot_def = slot->enabled;
    if (slot_def == NULL) {
        return;
    }

    if (weapon_index == 1) {
        range = g_floatMax;
        level = slot->level;
        if (level >= 1) {
            range = WeaponDef_GetRange(slot_def, level);
            target = Viewport_FindLockTarget(vp, g_weaponRangeSq[level], range);
            if ((u32)(uintptr_t)target != vp->lock) {
                vp->lock = (u32)(uintptr_t)target;
                vp->lock_time = g_gameTime;
            }
        } else {
            vp->lock = 0;
        }

        if ((slot_def->flags & WEAPON_DEF_AIM_ICONS) != 0) {
            /* The range is looked up again when the lock search did not produce one. */
            if (range == g_floatMax) {
                range = WeaponDef_GetRange(slot_def, slot->level);
            }
            Entity_CastAimRay(followed, aim_points[1], &vp->eye, &vp->aim_point, range);
            vp->unknown_148 = 0xffffffffu;
        }
    } else if (weapon_index == 2) {
        if ((slot_def->flags & WEAPON_DEF_AIM_ICONS) != 0 && (def->flags & 0x8000u) != 0) {
            launch_point = (const s32 *)(uintptr_t)def->unknown_88;
            Weapon_PredictImpact(&vp->aim_point, followed, *launch_point, slot);
            vp->unknown_148 = 0xffffffffu;
        }
    }
}
