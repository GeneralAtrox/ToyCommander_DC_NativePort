#include "game.h"

/* Stores the new PVR option; the stub is notified only when the value changes. */
void Pvr_SetOption(s32 on)
{
    u32 stubArgs[8] = {0};

    if (g_pvrOption == on) {
        return;
    }
    stubArgs[0] = (on != 0) ? 1u : 0u;
    Km_StubNotImplemented(stubArgs[0], stubArgs);
    g_pvrOption = on;
}
