#include "game.h"

/* Releases the snapshot texture: the surface is freed only in PVR render mode, then the
 * snapshot's first 0x28 bytes are cleared and the global pointer is reset. */
void Snapshot_Free(void)
{
    SpriteTexture *snapshot;

    snapshot = g_snapshot;
    if (snapshot == 0) {
        return;
    }
    if (g_renderMode == RENDER_MODE_PVR) {
        Texture_FreeSurface(snapshot);
    }
    Mem_Zero(snapshot, 0x28u);
    g_snapshot = 0;
}
