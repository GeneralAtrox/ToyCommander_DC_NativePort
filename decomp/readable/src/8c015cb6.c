#include "game.h"

static f32 Hud_MeterRatio(s32 value, s32 max_value)
{
    if (max_value > 0) {
        return (f32)value / (f32)max_value;
    }
    return 0.0f;
}

/* A meter below 0.2 blinks: its icon is drawn only while g_gameTime has bit 0x200 set. */
static s32 Hud_MeterVisible(f32 ratio)
{
    return !(0.19999999f > ratio) || (g_gameTime & 0x200u) != 0;
}

/* Alternate HUD meters: the fuel icon at (x, y) with its gauge at (x + 18, y + 3), and the health icon at
 * (x, y + 20) with its gauge at (x + 18, y + 23). */
void Hud_DrawUnitMetersAlt(Entity *unit, const HudMeterIcons *icons, f32 x, f32 y)
{
    UnitExt *ext = ENTITY_UNIT(unit);
    f32 gauge_x = x + 18.0f;
    f32 fuel_ratio;
    f32 health_ratio;
    SpriteTexture *tex;

    if (icons->fuel_tex > 0) {
        fuel_ratio = Hud_MeterRatio(ext->fuel, ext->fuel_max);
        if (Hud_MeterVisible(fuel_ratio)) {
            tex = Texture_Get(icons->fuel_tex);
            if (tex != NULL) {
                Sprite_DrawAtLayer(&g_hudHeader, tex, x, y, 0.100099996f);
            }
        }
        Hud_DrawMeterBar(gauge_x, y + 3.0f, fuel_ratio);
    }

    if (icons->health_tex <= 0) {
        return;
    }
    health_ratio = Hud_MeterRatio(ext->health, ext->max_health);
    if (Hud_MeterVisible(health_ratio)) {
        tex = Texture_Get(icons->health_tex);
        if (tex != NULL) {
            Sprite_DrawAtLayer(&g_hudHeaderRight, tex, x, y + 20.0f, 0.100099996f);
        }
    }
    Hud_DrawMeterBar(gauge_x, y + 23.0f, health_ratio);
}
