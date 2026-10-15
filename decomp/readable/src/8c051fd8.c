#include "game.h"

/* Clip to the whole screen: from the top-left pixel to the last one (the size less one). */
static void Fade_ClipToScreen(void)
{
    ClipRectFn clipRect;
    f32 maxX;
    f32 maxY;

    maxX = g_screenWidth - 1.0f;
    maxY = g_screenHeight - 1.0f;
    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    g_clipMaxX = maxX;
    g_clipMaxY = maxY;
    clipRect = g_clipRectFn;
    clipRect(0, 0, (s32)sh4_ftrc(maxX), (s32)sh4_ftrc(maxY));
}

/* Draws a full-screen quad of the fade colour at the fade's depth. An opaque colour uses the header without
 * alpha; otherwise the header with alpha is used. */
void Fade_Draw(const Fade *fade)
{
    f32 savedDepth;
    PvrPolyHeader *header;

    savedDepth = g_spriteDepthNoAlpha;
    g_spriteDepthNoAlpha = fade->depth;

    Fade_ClipToScreen();

    if ((fade->argb >> COLOR_ALPHA_SHIFT) == FADE_MAX_ALPHA) {
        header = &g_pvrHeaders[PVR_HEADER_NO_DEPTH];
    } else {
        header = &g_pvrHeaders[PVR_HEADER_NO_DEPTH | PVR_HEADER_ALPHA];
    }
    PvrHeader_Submit(header);

    Draw_RectStrip(fade->argb, 0.0f, 0.0f, g_screenWidth, g_screenHeight);

    Fade_ClipToScreen();

    g_spriteDepthNoAlpha = savedDepth;
}
