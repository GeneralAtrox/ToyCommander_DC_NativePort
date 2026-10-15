#include "game.h"

/* Draws the team marker sprite centred on (x, y), tinted with the current team's colour and the given alpha. */
void Hud_DrawTeamMarker(s32 alpha, f32 x, f32 y)
{
    SpriteTexture *tex = g_hudIconTextures[HUD_ICON_TEAM_MARKER];
    PvrPolyHeader *header = &g_hudHeaderTinted;
    f32 halfWidth;
    f32 halfHeight;
    f32 left;
    f32 top;
    f32 layer;
    u32 color;

    halfWidth = Texture_GetWidth(tex) * 0.5f;
    halfHeight = Texture_GetHeight(tex) * 0.5f;
    left = x - halfWidth;
    top = y - halfHeight;

    color = g_teamColors[g_hudTeam] & 0x00ffffffu;
    color = color | ((u32)alpha << 24);

    layer = 0.1002f;
    Sprite_DrawTintedAtLayer(header, tex, color, left, top, layer);
}
