#include "game.h"

/* Sets a sound channel's volume: the 0..127 volume is clamped and stored as 0..15. */
void SoundChan_SetVolume(s32 chan, s32 volume)
{
    s32 level = volume;

    if (level < 0) {
        level = 0;
    } else if (level > SOUND_VOLUME_MAX) {
        level = SOUND_VOLUME_MAX;
    }
    g_soundChannels[chan].volume = (s8)(level >> 3);
}
