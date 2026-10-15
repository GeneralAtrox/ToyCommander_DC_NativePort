#include "game.h"

/* Starts a fade in from the given color over the whole screen. Does nothing while a fade in is already running. */
void Screen_FadeIn(u32 argb, u32 duration)
{
    if ((g_gameFlags & GAME_FLAG_FADE_IN) != 0) {
        return;
    }

    Fade_Init(&g_screenFade, argb | 0xff000000u, duration, FADE_SCREEN_DEPTH);
    g_screenFade.flags = 0;
    g_gameFlags |= GAME_FLAG_FADE_IN;
    g_screenFadeDoneFn = 0;
}
