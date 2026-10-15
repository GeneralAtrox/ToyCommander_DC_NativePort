#include "game.h"

/* Frees every movie frame texture still in g_movieFrames and clears the frame list. The surface is only
 * released first when the renderer runs in PVR mode. The frame count is re-read after each frame because
 * the free calls may change it. */
s32 Movie_FreeFrames(MovieHooks *unused_hooks)
{
    s32 i;
    s32 count;

    (void)unused_hooks;
    count = g_movieFrameCount;
    for (i = 0; i < count; i++) {
        SpriteTexture *frame = g_movieFrames[i];

        if (frame != NULL) {
            if (g_renderMode == RENDER_MODE_PVR) {
                Texture_FreeSurface(frame);
            }
            Mem_FreeAligned(frame);
        }
        g_movieFrames[i] = NULL;
        count = g_movieFrameCount;
    }

    g_movieFrameCount = 0;
    return 0;
}
