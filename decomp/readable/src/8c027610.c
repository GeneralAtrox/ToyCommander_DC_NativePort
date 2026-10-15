#include "game.h"

/* The screen height is the word after g_screenWidth (it has no global name of its own). */
static f32 Splash_ScreenHeight(void)
{
    return *(f32 *)((u8 *)&g_screenWidth + 4);
}

/* Writes one vertex of the splash quad: a screen position, a texture coordinate and its PCW. */
static void Splash_WriteVertex(f32 x, f32 y, f32 u, f32 v, u32 pcw)
{
    TaVertexPos pos;
    Vec2 uv;

    pos.zero = 0.0f;
    pos.pos.x = x;
    pos.pos.y = y;
    pos.pos.z = FADE_SCREEN_DEPTH;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&pos, &uv, 0xffffffffu, PVR_OFFSET_ARGB_NONE, pcw);
}

/* Loads the splash image for the launcher mode and draws it as a full-screen quad every frame until the
 * fade-in finishes. The surface is freed afterwards when the render mode is PVR. */
void Splash_Show(void)
{
    const char *path;
    void *image;
    SpriteTexture tex;
    Fade fade;

    if (g_launcherMode != 0) {
        path = g_strNcPvr;
    } else {
        path = g_strTrueMotionPvr;
    }
    image = File_LoadMalloc(path);
    if (!image) {
        return;
    }
    Mem_Zero(&tex, SPRITE_TEXTURE_SIZE);
    if (Texture_LoadFromMemory(&tex, image, 0u) == 0u) {
        return;
    }
    Fade_Init(&fade, 0xff000000u, 150u, FADE_SCREEN_DEPTH);
    Mem_FreeAligned(image);

    for (;;) {
        f32 left;
        f32 right;
        f32 top_v;
        f32 bottom_v;
        s32 fade_done;

        Clock_Update();
        if (g_frameBeginFn() == 0) {
            break;
        }
        g_spriteDepthNoAlpha = 0.5f;

        /* Launcher mode fills the screen; otherwise the image is centred at the screen's full height,
         * with its texture coordinates cropped to the same band. */
        if (g_launcherMode != 0) {
            left = 0.0f;
            right = g_screenWidth;
            top_v = 0.0f;
            bottom_v = 1.0f;
        } else {
            left = g_screenWidth * 0.5f - tex.width * 0.5f;
            right = left + tex.width;
            top_v = (1.0f - Splash_ScreenHeight() * 0.001953125f) * 0.5f;
            bottom_v = 1.0f - top_v;
        }

        g_pvrHeaders[PVR_HEADER_TEXTURED].texture = &tex;
        PvrHeader_Submit(&g_pvrHeaders[PVR_HEADER_TEXTURED]);

        Splash_WriteVertex(left, 0.0f, 0.0f, top_v, PVR_PCW_VERTEX);
        Splash_WriteVertex(right, 0.0f, 1.0f, top_v, PVR_PCW_VERTEX);
        Splash_WriteVertex(left, Splash_ScreenHeight(), 0.0f, bottom_v, PVR_PCW_VERTEX);
        Splash_WriteVertex(right, Splash_ScreenHeight(), 1.0f, bottom_v, PVR_PCW_VERTEX_END);

        fade_done = Fade_StepIn(&fade);
        g_frameEndFn();
        if (fade_done != 0) {
            break;
        }
    }

    Pvr_WaitRenderDone();
    if (g_renderMode == RENDER_MODE_PVR) {
        Texture_FreeSurface(&tex);
    }
    /* Clears the texture header up to its width. */
    Mem_Zero(&tex, 0x28u);
}
