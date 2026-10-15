#include "game.h"

/* Smallest power of two (starting from 1) that is >= limit. */
static s32 Movie_Pow2AtLeast(s32 limit)
{
    u32 pow2 = 1;

    while ((s32)pow2 < limit) {
        pow2 <<= 1;
    }
    return (s32)pow2;
}

/* Releases the movie's frame textures and creates up to MOVIE_FRAME_MAX new ones sized to the video's
 * rectangle. Returns MOVIE_ERR_NO_FRAMES when no frame could be created. */
s32 Movie_AllocFrames(MovieHooks *hooks)
{
    LibImageInfo info;
    SpriteTexture *tex;
    s32 x = 0;
    s32 y = 0;
    s32 width = 0;
    s32 height = 0;
    s32 i;
    s32 pow2;

    (void)Lib_VideoGetRect(hooks->video, &x, &y, &width, &height);

    for (i = 0; i < g_movieFrameCount; i++) {
        if (g_movieFrames[i] != NULL) {
            if (g_renderMode == RENDER_MODE_PVR) {
                Texture_FreeSurface(g_movieFrames[i]);
            }
            Mem_FreeAligned(g_movieFrames[i]);
        }
        g_movieFrames[i] = NULL;
    }
    g_movieFrameCount = 0;

    while (g_movieFrameCount < MOVIE_FRAME_MAX) {
        Mem_Zero(&info, IMAGE_INFO_SIZE);
        info.unknown_1c = 0x903;

        tex = Mem_AllocAligned(SPRITE_TEXTURE_SIZE);
        if (tex != NULL) {
            Mem_Zero(tex, SPRITE_TEXTURE_SIZE);
            if (g_renderMode != RENDER_MODE_PVR ||
                Texture_CreateEmpty(tex, &info, width, height, 0) == 0) {
                Mem_FreeAligned(tex);
                tex = NULL;
            }
        }

        g_movieFrames[g_movieFrameCount] = tex;
        if (tex == NULL) {
            break;
        }
        g_movieFrameCount++;
    }

    if (g_movieFrames[0] == NULL) {
        return MOVIE_ERR_NO_FRAMES;
    }

    pow2 = Movie_Pow2AtLeast(width);
    g_movieUMax = (f32)width / (f32)pow2;
    pow2 = Movie_Pow2AtLeast(height);
    g_movieVMax = (f32)height / (f32)pow2;
    g_movieFrameIndex = 0;
    g_movieFrameRenderIds[0] = g_lastRenderId;
    return 0;
}
