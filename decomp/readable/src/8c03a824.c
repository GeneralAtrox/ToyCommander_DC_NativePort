#include "game.h"

/* The aim icon id of a weapon slot's weapon, or 0 when the weapon has no aim icon. */
static u32 slot_aim_icon(const WeaponSlot *slot)
{
    const WeaponDef *def = slot->enabled;

    if (def == NULL || (def->flags & WEAPON_DEF_AIM_ICONS) == 0u) {
        return 0u;
    }
    return WeaponDef_GetAimIcon(def, slot->level);
}

/* Draws the targeting display of a viewport's followed unit: the lock marker on the locked entity (with its
 * team marker), the enemy markers, and the aim icons of the main weapon and of the selected weapon. */
void Hud_DrawTargeting(Viewport *vp)
{
    UnitExt *unit = vp->followed->ext.unit;
    UnitDef *def;
    Entity *lock;
    UnitExt *lock_unit;
    Vec3 lock_view;
    /* One slot holds the lock's screen point and then the aim's view-space point; the aim's sprite point
     * is a second slot that is also read as a SpriteInst. */
    union {
        Vec3 view;
        ScreenPoint screen;
    } proj;
    union {
        ScreenPoint screen;
        SpriteInst sprite;
    } aim;
    u32 color;
    u32 icon;
    SpriteTexture *tex;

    if (unit->cam_mode != 1) {
        return;
    }
    def = unit->def;
    if (def == NULL || (def->flags & UNIT_DEF_TARGETING) == 0u) {
        return;
    }

    lock = (Entity *)(uintptr_t)vp->lock;
    if (lock != NULL) {
        Vec3_Transform(&lock_view, &g_viewTransform, &lock->body->xform.pos);
        Camera_ProjectPoint(&proj.screen, &lock_view);
        if (g_sceneIsGroup9 != 0u) {
            lock_unit = lock->ext.unit;
            color = g_teamColors[lock_unit->team];
            if (g_teamGame == 1 && lock->desc->kind >= 9 && g_hudTeam == lock_unit->team) {
                Hud_DrawTeamMarker(0x80, proj.screen.x, proj.screen.y);
            }
        } else {
            color = 0xff00ff00u;
        }
        Hud_DrawLockMarker(vp, &proj.screen, color);
    }

    if (g_sceneIsGroup9 != 0u && g_viewCount > 1) {
        Hud_DrawEnemyMarkers(vp);
    }

    icon = slot_aim_icon(&unit->slots[0]);
    if ((s32)icon > 0) {
        Vec3_Transform(&proj.view, &g_viewTransform, &vp->main_aim_point);
        Camera_ProjectPoint(&aim.screen, &proj.view);
        tex = Texture_Get(icon);
        Sprite_DrawTintedCentered(&g_hudHeaderAim, tex, vp->main_aim_color, aim.screen.x, aim.screen.y);
    }

    icon = slot_aim_icon(&unit->slots[unit->weapon]);
    if ((s32)icon > 0) {
        Vec3_Transform(&proj.view, &g_viewTransform, &vp->aim_point);
        Camera_ProjectPoint(&aim.screen, &proj.view);
        tex = Texture_Get(icon);
        if (unit->weapon == 1) {
            Sprite_DrawTintedCentered(&g_hudHeaderAimFlipped, tex, vp->unknown_148, aim.screen.x, aim.screen.y);
        } else {
            Sprite_DrawTextured(&aim.sprite, tex, vp->unknown_148);
        }
    }
}
