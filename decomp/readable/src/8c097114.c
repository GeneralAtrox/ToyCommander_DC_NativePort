#include "game.h"

/* Drains the movie stream: when wait is set, polls until the stream reports
 * completion (0 or 1); otherwise asks once and reports whether it finished. */
u32 Lib_MovieDrainStream(void *stream, s32 wait)
{
    u32 status;

    if (wait != 0) {
        for (;;) {
            Gd_ServerTick();
            status = (u32)Gd_StreamGetStat((void *)(uintptr_t)((s32)(uintptr_t)stream));
            if (status == 1u || status == 0u) {
                break;
            }
        }
        return 1u;
    }

    status = (u32)Gd_StreamGetStat((void *)(uintptr_t)((s32)(uintptr_t)stream));
    Gd_ServerTick();
    if (status == 1u || status == 0u) {
        return 1u;
    }
    return 0u;
}
