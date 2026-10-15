#include "game.h"

/* Fades the loading screen out: starts the screen fade, then draws the loading disc, text and sprite once per
 * frame until the fade reports done. */
void Menu_FadeOutLoadingScreen(void)
{
    Vec2 center = g_loadingFadeDiscCenter;
    s32 fade_done;

    Screen_FadeOut(0xff000000u, 300);

    do {
        while (g_frameBeginFn() == 0) {
        }

        Clock_Update();
        PvrHeader_Submit(&g_pvrHeaders[1]);
        Draw_Disc(&center, 0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 300.0f, 400.0f);
        Menu_DrawShadowText(g_textStrings[94], 0, 1, TEXTBOX_COLOR_DEFAULT, 0xffff6600u, 1,
                            1.0f, 320.0f, 420.0f, 0.98999995f);
        Menu_DrawSprite(&g_loadingSprite, g_loadingSprite.texture, TEXTBOX_COLOR_WHITE, 0,
                        64.0f, 0.0f, 576.0f, 512.0f, 0.98999995f);

        fade_done = Screen_UpdateFade();
        g_frameEndFn();
    } while (fade_done != 1);
}
