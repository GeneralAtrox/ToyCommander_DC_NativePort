#include "game.h"

/* Sets every paused sound voice back to playing. */
void Sound_ResumeAll(void)
{
    s32 i;

    for (i = 0; i < SOUND_VOICE_COUNT; i++) {
        SoundVoice *voice = &g_soundVoices[i];

        if (voice->state == SOUND_VOICE_PAUSED) {
            voice->state = SOUND_VOICE_PLAYING;
        }
    }
}
