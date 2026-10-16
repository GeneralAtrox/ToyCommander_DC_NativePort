#include "game.h"

/* fn_8c0580b8 takes an f32 in r7 (param_r7) next to r5: the call trap passes the float's bits in r7, not in fr4. */
void fn_8c010948(void)
{
    if (g_ready != 0u) {
        (void)fn_8c0580b8((u32)(uintptr_t)g_text, 0.0f);
        return;
    }
    g_ready = fn_8c010838();
}
