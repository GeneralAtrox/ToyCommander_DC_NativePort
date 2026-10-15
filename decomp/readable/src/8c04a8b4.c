#include "game.h"

/* Sets the CD audio volume, clamped to the range 0..0x7f. */
void Cdda_SetVolume(s32 volume)
{
    if (volume < 0) {
        volume = 0;
    } else if (volume > 0x7f) {
        volume = 0x7f;
    }
    g_cdVolume = volume;
}
