#include "game.h"

/* Draws the ammo count at (x, y). Counts 0-9 also get a '0' in front of the text; counts above 99 show 99. */
void Hud_DrawAmmoCount(s32 count, f32 x, f32 y)
{
    char text[4];
    const char *digits;
    s32 shown;
    f32 depth;

    g_spriteDepthNoAlpha = 0.9999999f;

    if ((u32)count < 10u) {
        digits = Text_FormatInt(count);
        Shc_StrCpyUnaligned(text + 1, digits, (u32)count);
        text[0] = '0';
    } else {
        shown = count;
        if ((u32)count > 99u) {
            shown = 99;
        }
        digits = Text_FormatInt(shown);
        Shc_StrCpyUnaligned(text, digits, (u32)shown);
    }

    depth = g_spriteDepthNoAlpha - 0.1002f;

    sh4_set_r(14, sh4_r(14));
    Menu_DrawShadowText(text, 0, 0u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0, 0.59999996f, x, y, depth);
}
