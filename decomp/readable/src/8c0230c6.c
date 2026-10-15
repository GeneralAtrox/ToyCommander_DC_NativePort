#include "game.h"

/* Sets the CD audio volume from a 0..1 float; the level is truncated and clamped to 0..127. */
void Cdda_SetVolumeF(f32 volume)
{
    s32 level;

    level = sh4_ftrc(volume * 127.0f);
    if (level < 0) {
        level = 0;
    } else if (level > 127) {
        level = 127;
    }
    Cdda_SetVolume(level);
}
