#include "game.h"

/* Starts a PVR scene from the global display config; begins a pass only if the KM call succeeds. */
s32 Pvr_BeginScene(void)
{
    s32 status;

    status = kmBeginScene(&g_kmConfig);
    if (status != 0) {
        return 0;
    }

    Pvr_BeginPass();
    return 1;
}
