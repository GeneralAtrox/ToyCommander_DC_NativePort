#include "game.h"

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
    Vec3 lock_view_pos;
    /* Scratch words the original reuses: the lock marker's point, then the weapon's view position. */
    union {
        ScreenPoint point;
        Vec3 view_pos;
    } scratch;
    ScreenPoint weapon_point;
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

    /* The locked entity: its lock marker at its screen position; in a team game the unit of the HUD team also
     * gets a team marker. */
    locked = (Entity *)(uintptr_t)vp->lock;
    if (locked != NULL) {
        Vec3_Transform(&lock_view_pos, &g_viewTransform, &locked->body->xform.pos);
        Camera_ProjectPoint(&scratch.point, &lock_view_pos);
        if (g_sceneIsGroup9 != 0u) {
            s32 team;

            team = locked->ext.unit->team;
            color = g_teamColors[team];
            if (g_teamGame == 1 && locked->desc->kind >= ENTITY_KIND_MIN_158 && g_hudTeam == team) {
                Hud_DrawTeamMarker(0x80, scratch.point.x, scratch.point.y);
            }
        } else {
            color = 0xff00ff00u;
        }
        Hud_DrawLockMarker(vp, &scratch.point, color);
    }
    if (g_sceneIsGroup9 != 0u && g_viewCount > 1) {
        Hud_DrawEnemyMarkers(vp);
    }

    /* Main weapon (slot 0): its icon is at the viewport's first offset, with the colour stored after it. */
    slot = &unit->slots[0];
    icon = Hud_SlotAimIcon(slot);
    if ((s32)icon > 0) {
        Vec3_Transform(&scratch.view_pos, &g_viewTransform, (Vec3 *)((u8 *)vp + 0x120));
        Camera_ProjectPoint(&weapon_point, &scratch.view_pos);
        color = *(u32 *)((u8 *)vp + 0x12c);
        tex = Texture_Get(icon);
        Sprite_DrawTintedCentered(&g_hudHeaderAim, tex, color, weapon_point.x, weapon_point.y);
    }

    /* Selected weapon: its icon is at the viewport's second offset. Weapon 1 uses the flipped header; the others
     * draw the projected point as a sprite (ScreenPoint and SpriteInst share their layout). */
    slot = &unit->slots[unit->weapon];
    icon = Hud_SlotAimIcon(slot);
    if ((s32)icon > 0) {
        Vec3_Transform(&scratch.view_pos, &g_viewTransform, (Vec3 *)((u8 *)vp + 0x13c));
        Camera_ProjectPoint(&weapon_point, &scratch.view_pos);
        if (unit->weapon == 1) {
            color = *(u32 *)((u8 *)vp + 0x148);
            tex = Texture_Get(icon);
            Sprite_DrawTintedCentered(&g_hudHeaderAimFlipped, tex, color, weapon_point.x, weapon_point.y);
        } else {
            tex = Texture_Get(icon);
            color = *(u32 *)((u8 *)vp + 0x148);
            Sprite_DrawTextured((const SpriteInst *)(const void *)&weapon_point, tex, color);
        }
    }
}
