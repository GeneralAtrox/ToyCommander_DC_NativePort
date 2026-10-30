#include "game.h"

/* Sets every paused sound voice back to playing. Hands back the registers the original leaves: r4 the last voice,
 * r5 zero, r6 the end of the voice table, r7 1 when a voice was resumed (else its entry value). */
void Sound_ResumeAll(void)
{
    SoundVoice *voice;
    SoundVoice *end = g_soundVoices + SOUND_VOICE_COUNT;
    u32 resumed = sh4_r(7);

    for (voice = g_soundVoices; voice < end; voice++) {
        if (voice->state == SOUND_VOICE_PAUSED) {
            voice->state = SOUND_VOICE_PLAYING;
            resumed = 1;
        }
    }

    sh4_set_r(4, (u32)(uintptr_t)(end - 1));
    sh4_set_r(5, 0);
    sh4_set_r(6, (u32)(uintptr_t)end);
    sh4_set_r(7, resumed);
}
