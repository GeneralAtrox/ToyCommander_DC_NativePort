#include "game.h"

/* Runs one step of the screen fade. A fade out or fade in runs until its step function returns 1; then its flags
 * are cleared and the done callback, if set, is called. Returns 1 when nothing needs to be done. */
s32 Screen_UpdateFade(void)
{
    u32 flags;
    s32 result;
    FadeDoneFn on_done;

    flags = g_gameFlags;
    if ((flags & 0x200u) != 0) {
        return 1;
    }

    if ((flags & GAME_FLAG_FADE_OUT) != 0) {
        result = Fade_StepOut(&g_screenFade);
    } else if ((flags & GAME_FLAG_FADE_IN) != 0) {
        result = Fade_StepIn(&g_screenFade);
    } else {
        return 1;
    }

    if (result == 1) {
        g_gameFlags &= ~(GAME_FLAG_FADE_OUT | GAME_FLAG_FADE_IN);
        on_done = g_screenFadeDoneFn;
        if (on_done != NULL) {
            on_done(&g_screenFade);
        }
    }
    return result;
}
