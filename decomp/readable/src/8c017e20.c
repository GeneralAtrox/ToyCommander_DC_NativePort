#include "game.h"

/* Starts a fade-out to argb over duration ms, unless one is already running. */
void Screen_FadeOut(u32 argb, u32 duration)
{
    if ((g_gameFlags & GAME_FLAG_FADE_OUT) != 0) {
        return;
    }
    Fade_Init(&g_screenFade, argb & COLOR_RGB_MASK, duration, FADE_SCREEN_DEPTH);
    g_screenFade.flags = 0;
    g_gameFlags |= GAME_FLAG_FADE_OUT;
    g_screenFadeDoneFn = 0;
}
