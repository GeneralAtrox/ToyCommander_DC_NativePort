#include "game.h"

/* The ARGB tint of one unit's icon. */
static u32 Hud_UnitIconColor(Entity *unit, Entity *followed, u32 flag_08)
{
    u32 now;
    u32 since_damage;
    u32 level;
    f32 fade;

    now = g_gameTime;
    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0x80ff0000u;
    }
    if ((unit->state_flags & 0x4000u) != 0) {
        /* Word 0x00 of the entity (not declared in the headers): g_gameTime when it was last damaged. */
        since_damage = now - *(u32 *)unit;
        fade = (f32)(s32)since_damage;
        if ((s32)since_damage < 0) {
            fade = fade + 4294967296.0f;
        }
        fade = fade * 1.0199999f;
        level = 0xffu - (u32)sh4_ftrc(fade);
        return 0xff000000u | ((level & 0xffu) << 16);
    }
    if (unit != followed) {
        return 0xc8ffffffu;
    }
    if (flag_08 != 0) {
        return 0xffffffffu;
    }
    /* The followed unit's icon pulses in alpha. */
    fade = Math_Cos((s32)(now * 80u)) * 96.0f;
    level = (u32)sh4_ftrc(fade) + 159u;
    return ((level & 0xffu) << 24) | 0x00ffffffu;
}

/* Draws the icon of each unit in the viewport's unit list, right to left along the bottom of the HUD area. */
void Hud_DrawUnitIcons(Viewport *vp)
{
    HudRect *hud;
    Entity **units;
    u32 unit_count;
    Entity *followed;
    u32 flag_08;
    f32 icon_x;
    f32 icon_y;
    u32 i;

    /* The unit count is at Viewport word 0x9c and the Entity * list from 0xa0 (neither is declared in the headers). */
    unit_count = *(u32 *)((u8 *)vp + 0x9c);
    if (unit_count == 0) {
        return;
    }

    hud = VIEWPORT_HUD(vp);
    units = (Entity **)((u8 *)vp + 0xa0);
    followed = VIEWPORT_ENTITY(vp);
    /* Viewport word 0x08 (not declared in the headers): when nonzero, icons only show while g_gameTime & 0x200. */
    flag_08 = *(u32 *)((u8 *)vp + 0x08);
    icon_x = hud->right - 32.0f;
    icon_y = hud->bottom - 48.0f;

    for (i = unit_count; (s32)i > 0; i--) {
        Entity *unit = units[i - 1];
        UnitExt *ext = ENTITY_UNIT(unit);
        UnitDef *def;
        u32 tex_id;

        PvrHeader_Submit(g_pvrHeaders);

        /* UnitExt word 0x150 (not declared in the headers) must be 1. */
        if (*(u32 *)((u8 *)ext + 0x150) != 1) {
            continue;
        }
        def = UNIT_DEF(ext);
        if (!def || (def->flags & UNIT_DEF_METERS) == 0) {
            continue;
        }

        /* Word 0x14 of the meter icons (not declared in the headers): the icon texture, drawn when above 0. */
        tex_id = *(u32 *)((u8 *)def->meters + 0x14);
        if ((s32)tex_id > 0) {
            u32 color = Hud_UnitIconColor(unit, followed, flag_08);

            if (flag_08 == 0 || (g_gameTime & 0x200u) != 0) {
                Hud_DrawIconTinted(tex_id, color, icon_x, icon_y);
            }
        }
        icon_x = icon_x - 40.0f;
    }
}
