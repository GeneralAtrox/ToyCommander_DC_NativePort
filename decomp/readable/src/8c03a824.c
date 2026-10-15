#include "game.h"

/* Draws the lock marker of the locked entity at its screen position. In a team game the unit of the HUD team
 * also gets a team marker. */
static void Hud_DrawLockedTarget(Viewport *vp, Entity *locked)
{
    Vec3 view_pos;
    ScreenPoint point;
    u32 color;
    s32 team;

    Vec3_Transform(&view_pos, &g_viewTransform, &locked->body->xform.pos);
    Camera_ProjectPoint(&point, &view_pos);
    if (g_sceneIsGroup9 != 0u) {
        team = locked->ext.unit->team;
        color = g_teamColors[team];
        if (g_teamGame == 1 && locked->desc->kind >= ENTITY_KIND_MIN_158 && g_hudTeam == team) {
            Hud_DrawTeamMarker(0x80, point.x, point.y);
        }
    } else {
        color = 0xff00ff00u;
    }
    Hud_DrawLockMarker(vp, &point, color);
}

/* The aim icon of a weapon slot's weapon at the slot's level; 0 when the weapon has no aim icons. */
static u32 Hud_SlotAimIcon(const WeaponSlot *slot)
{
    WeaponDef *def;

    def = slot->enabled;
    if (def == NULL || (def->flags & WEAPON_DEF_AIM_ICONS) == 0u) {
        return 0u;
    }
    return WeaponDef_GetAimIcon(def, slot->level);
}

/* Draws the targeting display of the viewport's unit: the marker of the locked entity, the enemy markers in a
 * multi-view game, and the aim icons of the main weapon and of the selected weapon. */
void Hud_DrawTargeting(Viewport *vp)
{
    UnitExt *unit;
    Entity *locked;
    WeaponSlot *slot;
    Vec3 view_pos;
    ScreenPoint point;
    u32 icon;
    u32 color;
    SpriteTexture *tex;

    unit = vp->followed->ext.unit;
    if (*(u32 *)((u8 *)unit + 0x2b4) != 1u) {
        return;
    }
    if (unit->def == NULL || (unit->def->flags & UNIT_DEF_TARGETING) == 0u) {
        return;
    }

    locked = (Entity *)(uintptr_t)vp->lock;
    if (locked != NULL) {
        Hud_DrawLockedTarget(vp, locked);
    }
    if (g_sceneIsGroup9 != 0u && g_viewCount > 1) {
        Hud_DrawEnemyMarkers(vp);
    }

    /* Main weapon (slot 0): its icon is at the viewport's first offset, with the colour stored after it. */
    slot = &unit->slots[0];
    icon = Hud_SlotAimIcon(slot);
    if ((s32)icon > 0) {
        Vec3_Transform(&view_pos, &g_viewTransform, (Vec3 *)((u8 *)vp + 0x120));
        Camera_ProjectPoint(&point, &view_pos);
        color = *(u32 *)((u8 *)vp + 0x12c);
        tex = Texture_Get(icon);
        Sprite_DrawTintedCentered(&g_hudHeaderAim, tex, color, point.x, point.y);
    }

    /* Selected weapon: its icon is at the viewport's second offset. Weapon 1 uses the flipped header; the others
     * draw the projected point as a sprite (ScreenPoint and SpriteInst share their layout). */
    slot = &unit->slots[unit->weapon];
    icon = Hud_SlotAimIcon(slot);
    if ((s32)icon > 0) {
        Vec3_Transform(&view_pos, &g_viewTransform, (Vec3 *)((u8 *)vp + 0x13c));
        Camera_ProjectPoint(&point, &view_pos);
        if (unit->weapon == 1) {
            color = *(u32 *)((u8 *)vp + 0x148);
            tex = Texture_Get(icon);
            Sprite_DrawTintedCentered(&g_hudHeaderAimFlipped, tex, color, point.x, point.y);
        } else {
            tex = Texture_Get(icon);
            color = *(u32 *)((u8 *)vp + 0x148);
            Sprite_DrawTextured((const SpriteInst *)(const void *)&point, tex, color);
        }
    }
}
