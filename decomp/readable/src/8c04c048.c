#include "game.h"

/* Sets the vsync interval: vsync_wait = frames - 1. For frames <= 0 the magnitude
   is also stored in vsync_wait_neg as 1 - frames. Unsigned math avoids overflow on negation. */
s32 Gfx_SetVsyncInterval(s32 frames)
{
    KmDriverState *driver = &g_kmDriverState;
    u32 interval = (u32)frames;

    if (frames <= 0) {
        interval = 0u - interval;
        driver->vsync_wait_neg = (s32)(interval + 1u);
    }
    driver->vsync_wait = (s32)(interval - 1u);
    return 0;
}
