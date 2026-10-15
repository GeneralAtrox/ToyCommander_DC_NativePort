#include "game.h"

/* game.h declares g_spriteDepthNoAlpha const, but the HUD changes it around its dial needles. */
static void Hud_SetSpriteDepthNoAlpha(f32 depth)
{
    *(f32 *)&g_spriteDepthNoAlpha = depth;
}

/* value / max_value as a fraction, or 0 when there is no positive max. */
static f32 Hud_MeterRatio(s32 value, s32 max_value)
{
    if (max_value <= 0) {
        return 0.0f;
    }
    return (f32)value / (f32)max_value;
}

/* The low-gauge texture replaces the normal one while the gauge is below 20% and g_gameTime & 0x200 is set. */
static u32 Hud_MeterTextureId(s32 normal_id, s32 low_id, f32 ratio)
{
    if (0.19999999f > ratio && (g_gameTime & 0x200u) != 0) {
        return (u32)low_id;
    }
    return (u32)normal_id;
}

/* Draws a unit's frame icon, then its fuel and health icons, and the dial needles for both gauges. */
void Hud_DrawUnitMeters(Entity *unit, const HudMeterIcons *icons, f32 x, f32 y)
{
    UnitExt *ext = ENTITY_UNIT(unit);
    f32 fuel_ratio;
    f32 health_ratio;
    f32 icon_x;

    if (icons->frame_tex > 0) {
        SpriteTexture *frame_icon = Texture_Get((u32)icons->frame_tex);
        Sprite_DrawAtLayer(&g_hudHeaderRight, frame_icon, x, y, 0.1002f);
    }

    fuel_ratio = Hud_MeterRatio(ext->fuel, ext->fuel_max);
    health_ratio = Hud_MeterRatio(ext->health, ext->max_health);
    icon_x = x + 16.0f;

    if (icons->tex_04 > 0) {
        SpriteTexture *fuel_icon = Texture_Get(Hud_MeterTextureId(icons->tex_04, icons->fuel_tex, fuel_ratio));
        Sprite_DrawAtLayer(&g_hudHeaderRight, fuel_icon, icon_x, y + 35.0f, 0.100099996f);
    }

    if (icons->health_tex > 0) {
        SpriteTexture *health_icon = Texture_Get(Hud_MeterTextureId(icons->health_tex, icons->tex_10, health_ratio));
        Sprite_DrawAtLayer(&g_hudHeaderRight, health_icon, icon_x, y + 96.0f, 0.100099996f);
    }

    Hud_SetSpriteDepthNoAlpha(0.89999986f);
    Hud_DrawDialNeedles(x, y, fuel_ratio, health_ratio);
    Hud_SetSpriteDepthNoAlpha(0.9999999f);
}
