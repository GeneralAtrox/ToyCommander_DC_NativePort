#include "game.h"

/* Draws the pause snapshot as a full-screen rectangle at the no-alpha sprite depth. Runs only after the frame
 * begin hook succeeds and a snapshot exists; waits for any pending snapshot upload first. */
s32 Frame_BeginWithSnapshot(void)
{
    f32 savedSpriteDepth;

    if (g_frameBeginFn() == 0) {
        return 0;
    }
    if (g_snapshot == NULL) {
        return 1;
    }

    savedSpriteDepth = g_spriteDepthNoAlpha;
    g_spriteDepthNoAlpha = SNAPSHOT_DEPTH;

    if (g_snapshotUploadPending != 0u) {
        while (Pvr_TextureQueueBusy() != 0u) {
        }
        g_snapshotUploadPending = 0u;
    }

    Draw_TexturedRectNoDepth(g_snapshot,
                             0.0f,
                             0.0f,
                             g_screenWidth,
                             g_screenHeight,
                             0.0f,
                             0.0f,
                             g_snapshotUMax,
                             g_snapshotVMax);

    g_spriteDepthNoAlpha = savedSpriteDepth;
    return 1;
}
