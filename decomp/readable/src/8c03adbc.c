#include "game.h"

/* Draws the icons of a viewport's units along the bottom-right corner of its HUD, one per unit whose definition
 * has meters, moving left by 40 pixels after each such unit. The last unit in the list is drawn first. */
void Hud_DrawUnitIcons(Viewport *vp)
{
    HudRect *hud;
    Entity *followed;
    s32 index;
    f32 x;
    f32 y;

    if (vp->unit_count == 0) {
        return;
    }

    followed = vp->followed;
    hud = VIEWPORT_HUD(vp);
    x = hud->right - 32.0f;
    y = hud->bottom - 48.0f;

    for (index = vp->unit_count - 1; index >= 0; index--) {
        Entity *entity;
        UnitExt *unit;
        UnitDef *def;
        HudMeterIcons *meters;
        s32 icon_tex;
        u32 now;
        u32 color;

        entity = vp->units[index];
        unit = entity->ext.unit;
        PvrHeader_Submit(g_pvrHeaders);

        if (unit->value_150 != 1) {
            continue;
        }
        def = unit->def;
        if (def == 0 || (def->flags & UNIT_DEF_METERS) == 0) {
            continue;
        }

        /* Word 0x14 lies past the fields HudMeterIcons declares: the texture id of the unit's icon. */
        meters = def->meters;
        icon_tex = *(s32 *)((u8 *)meters + 0x14);
        if (icon_tex > 0) {
            now = g_gameTime;
            if ((entity->state_flags & ENTITY_STATE_HALTED) != 0) {
                color = 0x80ff0000u;
            } else if ((entity->state_flags & ENTITY_STATE_HIT) != 0) {
                /* Green fades from full to none over about 0xff units of time after a hit. */
                u32 elapsed = now - entity->hit_time;
                f32 fade = (f32)(s32)elapsed;
                s32 level;
                u32 green;

                if ((s32)elapsed < 0) {
                    fade = fade + 4294967296.0f;
                }
                fade = fade * 1.0199999f;
                level = sh4_ftrc(fade);
                green = (0xffu - (u32)level) & 0xffu;
                color = 0xff000000u | (green << 16);
            } else if (entity != followed) {
                color = 0xc8ffffffu;
            } else if (vp->value_08 != 0) {
                color = COLOR_WHITE;
            } else {
                /* The followed unit's alpha pulses with a cosine of the game time. */
                f32 wave = Math_Cos((s32)(now * 80u));
                s32 alpha = sh4_ftrc(wave * 96.0f);

                color = ((((u32)alpha + 159u) & 0xffu) << COLOR_ALPHA_SHIFT) | COLOR_RGB_MASK;
            }

            /* A viewport with value_08 set blinks its icons (drawn only while g_gameTime has bit 0x200). */
            if (vp->value_08 == 0 || (g_gameTime & 0x200u) != 0) {
                Hud_DrawIconTinted((u32)icon_tex, color, x, y);
            }
        }

        x = x - 40.0f;
    }
}
