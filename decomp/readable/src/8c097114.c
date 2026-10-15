#include "game.h"

/* Drains the movie stream: when wait is set, polls until the stream reports
 * completion (0 or 1); otherwise asks once and reports whether it finished. */
u32 Lib_MovieDrainStream(void *stream, s32 wait)
{
    u32 status;

    if (wait != 0) {
        for (;;) {
            fn_8c0b315c();
            status = (u32)fn_8c0b2db8((s32)(uintptr_t)stream);
            if (status == 1u || status == 0u) {
                break;
            }
        }
        return 1u;
    }

    status = (u32)fn_8c0b2db8((s32)(uintptr_t)stream);
    fn_8c0b315c();
    if (status == 1u || status == 0u) {
        return 1u;
    }
    return 0u;
}
