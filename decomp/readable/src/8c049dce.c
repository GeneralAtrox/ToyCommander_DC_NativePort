#include "game.h"

/* Resumes CDDA playback by clearing the paused flag of the pending request, if CDDA is enabled. */
void Cdda_Resume(void)
{
    if (g_cdda.enabled != 0u) {
        g_cdda.request.paused = 0u;
    }
}
