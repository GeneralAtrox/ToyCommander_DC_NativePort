/* BROKEN CONTROL: 1.0f instead of 0.0f in r7. */
#include "game.h"

void fn_8c010948(void)
{
    if (g_ready != 0u) {
        (void)fn_8c0580b8((u32)(uintptr_t)g_text, 1.0f);
        return;
    }
    g_ready = fn_8c010838();
}
