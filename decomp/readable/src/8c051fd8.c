#include "game.h"

/* The clip callback: four integer arguments, then the float registers fr4..fr7 the caller leaves set. */
typedef void (*ClipRectWithRegsFn)(s32 x0, s32 y0, s32 x1, s32 y1, f32 fr4, f32 fr5, f32 fr6, f32 fr7);

/* Sets the clip rectangle to the whole screen: from the top-left pixel to maxX, maxY. */
static void Fade_SetClipBounds(f32 maxX, f32 maxY)
{
    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    g_clipMaxX = maxX;
    g_clipMaxY = maxY;
}

/* Draws a full-screen quad of the fade colour at the fade's depth. An opaque colour uses the header without
 * alpha; otherwise the header with alpha is used. The screen is clipped before and after the quad. */
void Fade_Draw(const Fade *fade)
{
    f32 savedDepth;
    f32 maxX;
    f32 maxY;
    ClipRectWithRegsFn clipRect;
    PvrPolyHeader *header;

    savedDepth = g_spriteDepthNoAlpha;
    g_spriteDepthNoAlpha = fade->depth;

    maxX = g_screenWidth - 1.0f;
    maxY = g_screenHeight - 1.0f;
    Fade_SetClipBounds(maxX, maxY);
    clipRect = (ClipRectWithRegsFn)g_clipRectFn;
    clipRect(0, 0, (s32)sh4_ftrc(maxX), (s32)sh4_ftrc(maxY), maxY, maxX, 0.0f, 0.0f);

    if ((fade->argb >> COLOR_ALPHA_SHIFT) == FADE_MAX_ALPHA) {
        header = &g_pvrHeaders[PVR_HEADER_NO_DEPTH];
    } else {
        header = &g_pvrHeaders[PVR_HEADER_NO_DEPTH | PVR_HEADER_ALPHA];
    }
    PvrHeader_Submit(header);

    Draw_RectStrip(fade->argb, 0.0f, 0.0f, g_screenWidth, g_screenHeight);

    maxX = g_screenWidth - 1.0f;
    maxY = g_screenHeight - 1.0f;
    Fade_SetClipBounds(maxX, maxY);
    clipRect = (ClipRectWithRegsFn)g_clipRectFn;
    clipRect(0, 0, (s32)sh4_ftrc(maxX), (s32)sh4_ftrc(maxY), 0.0f, maxY, 0.0f, maxX);

    g_spriteDepthNoAlpha = savedDepth;
}
