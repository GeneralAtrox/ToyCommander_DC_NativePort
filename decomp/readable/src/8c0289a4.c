#include "game.h"

/* Draws the loading screen (a disc and a textured sprite) on two frames. Each frame is drawn only while the
 * frame begin hook returns nonzero, and is closed by the frame end hook. */
void Menu_DrawLoadingScreen(void)
{
    Vec2 disc_center;
    FrameHookFn frame_begin;
    s32 frame;

    disc_center = g_loadingDiscCenter;

    for (frame = 0; frame < 2; frame++) {
        frame_begin = g_frameBeginFn;
        if (frame_begin() == 0) {
            continue;
        }

        PvrHeader_Submit(&g_pvrHeaders[1]);

        Draw_Disc(&disc_center, 0xffb9bcdc, 0xff1031c9, 0xff04192e, 300.0f, 400.0f);

        Menu_DrawShadowText(g_textStrings[94], 0, 1, TEXTBOX_COLOR_DEFAULT, 0xffff6600, 1,
                            1.0f, 320.0f, 420.0f, 0.98999995f);

        Menu_DrawSprite(&g_loadingSprite, g_loadingSprite.texture, 0xffffffff, 0,
                        64.0f, 0.0f, 576.0f, 512.0f, 0.98999995f);

        g_frameEndFn();
    }
}
