#include "game.h"

/* Draws the screen-margin preview: three sprite columns on the left, icons on the right
   and bottom edges, and the dial needles in the top-left corner. */
void Hud_DrawMarginPreview(void)
{
    f32 marginLeft = (f32)g_screenMarginsEdit[0];
    f32 marginTop = (f32)g_screenMarginsEdit[1];
    f32 rightX = (g_screenWidth - (f32)g_screenMarginsEdit[2]) - 1.0f;
    f32 bottomY = (g_screenHeight - (f32)g_screenMarginsEdit[3]) - 1.0f;
    SpriteTexture *tex;
    f32 iconY;

    tex = Texture_Get(0x4000000b);
    Sprite_DrawAtLayer(&g_hudHeaderRight, tex, marginLeft, marginTop, 0.1002f);

    tex = Texture_Get(0x4000000c);
    Sprite_DrawAtLayer(&g_hudHeaderRight, tex, marginLeft + 16.0f, marginTop + 35.0f, 0.100099996f);

    tex = Texture_Get(0x4000000d);
    Sprite_DrawAtLayer(&g_hudHeaderRight, tex, marginLeft + 16.0f, marginTop + 96.0f, 0.100099996f);

    /* g_spriteDepthNoAlpha is const in game.h, but the game rewrites it here, around the needles. */
    *(f32 *)&g_spriteDepthNoAlpha = 0.89999986f;
    Hud_DrawDialNeedles(marginLeft, marginTop, 1.0f, 1.0f);
    *(f32 *)&g_spriteDepthNoAlpha = 0.9999999f;

    tex = Texture_Get(0x4000000e);
    Hud_DrawIconRight(tex, rightX, marginTop);

    iconY = bottomY - 17.0f;
    Hud_DrawAmmoCount(21, marginLeft + 16.0f, iconY);

    iconY = iconY - 61.0f;
    tex = Texture_Get(0x4000000f);
    Hud_DrawIcon(tex, marginLeft, iconY);

    Hud_DrawIconTinted(0x40000010, 0xffffffffu, rightX - 32.0f, bottomY - 48.0f);
}
