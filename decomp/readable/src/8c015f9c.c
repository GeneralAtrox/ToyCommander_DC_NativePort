#include "game.h"

/* Draws a radar blip for blip 1..12: its team's colour, and a square, cross or triangle chosen by blip.
 * offset's x and z, scaled by 42 / range, place it on the radar whose corner is (x, y). */
void Hud_DrawRadarBlip(const Vec3 *offset, SpriteTexture *unused_tex, s32 blip, f32 x, f32 y, f32 range)
{
    s32 blip_index;
    s32 shape;
    s32 team;
    u32 color;
    f32 centre_x;
    f32 centre_y;

    (void)unused_tex;
    if (blip <= 0 || blip > 12) {
        return;
    }

    centre_x = (x - 51.0f) + ((offset->x * 42.0f) / range);
    centre_y = (y + 46.0f) + ((offset->z * 42.0f) / range);

    blip_index = blip - 1;
    shape = (s32)((u32)Shc_ModS32(RADAR_BLIP_PER_TEAM, blip_index) + 1u);
    team = Shc_DivS32((u32)RADAR_BLIP_PER_TEAM, (u32)blip_index);
    color = g_teamColors[team];

    PvrHeader_SubmitFlatNoDepth();

    g_spriteDepthNoAlpha = 0.89989984f;

    if (shape == RADAR_SHAPE_CROSS) {
        Draw_RectStrip(color, centre_x - 4.0f, centre_y - 1.0f, centre_x + 4.0f, centre_y + 1.0f);
        Draw_RectStrip(color, centre_x - 1.0f, centre_y - 4.0f, centre_x + 1.0f, centre_y + 4.0f);
    } else if (shape == RADAR_SHAPE_TRIANGLE) {
        PvrVertex_SendColor(centre_x, centre_y - 3.0f, g_spriteDepthNoAlpha, color);
        PvrVertex_SendColor(centre_x - 3.0f, centre_y + 3.0f, g_spriteDepthNoAlpha, color);
        PvrVertex_SendColorEnd(centre_x + 3.0f, centre_y + 3.0f, g_spriteDepthNoAlpha, color);
    } else {
        Draw_RectStrip(color, centre_x - 3.0f, centre_y - 3.0f, centre_x + 3.0f, centre_y + 3.0f);
    }

    g_spriteDepthNoAlpha = 0.9999999f;
}
