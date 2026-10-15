#include "game.h"

/* Returns the first free voice. When every voice is busy or running, stops the oldest started voice that is not
 * busy and returns its index; returns -1 when there is none. */
s32 Sound_AllocVoice(void)
{
    SoundVoice *voices = g_soundVoices;
    s32 oldest = -1;
    u32 oldest_age = 0xffffffffu;
    s32 i;

    for (i = 0; i < SOUND_VOICE_COUNT; i++) {
        SoundVoice *voice = &voices[i];
        u32 age;

        if (voice->state == SOUND_VOICE_FREE) {
            return i;
        }
        if (voice->busy != 0) {
            continue;
        }
        age = voice->age;
        if (age == 0u || age >= oldest_age) {
            continue;
        }
        oldest = i;
        oldest_age = age;
    }

    if (oldest >= 0) {
        SoundVoice_Stop(&voices[oldest]);
    }
    return oldest;
}
