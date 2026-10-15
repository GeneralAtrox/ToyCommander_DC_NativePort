#include "game.h"

/* Draws the render texture stretched over the screen, once its last render has finished and a scene
 * has begun. The sprite depth is set to the no-alpha value for the draw and restored afterwards. */
s32 Pvr_DrawRenderTexture(void)
{
    SpriteTexture *tex;
    f32 savedDepth;
    f32 screenWidth;
    f32 screenHeight;
    f32 texWidth;
    f32 texHeight;
    s32 status;

    if (g_renderTexture == NULL) {
        return 0;
    }

    do {
        status = Km_GetTextureStatus(g_renderTextureId);
    } while (status != PVR_RENDER_DONE_MIN && status != PVR_RENDER_DONE_MAX);

    if (Pvr_BeginScene() == 0) {
        return 0;
    }

    savedDepth = g_spriteDepthNoAlpha;
    g_spriteDepthNoAlpha = 9.99999941e-08f;

    tex = g_renderTexture;
    if (tex != NULL) {
        texWidth = tex->width;
        texHeight = tex->height;
    } else {
        texWidth = 0.0f;
        texHeight = 0.0f;
    }

    screenWidth = g_screenWidth;
    screenHeight = g_screenHeight;

    Draw_TexturedRectNoDepth(tex, 0.0f, 0.0f, screenWidth, screenHeight, 0.0f, 0.0f,
                             screenWidth / texWidth, screenHeight / texHeight);

    g_spriteDepthNoAlpha = savedDepth;
    return 1;
}
