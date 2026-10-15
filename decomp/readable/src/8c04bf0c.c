#include "game.h"

/* Resumes a paused sound voice: it plays again if it was paused. */
void Sound_Resume(s32 handle)
{
    SoundVoice *voice;

    voice = Sound_FindVoice(handle);
    if (voice == NULL) {
        return;
    }
    if (voice->state == SOUND_VOICE_PAUSED) {
        voice->state = SOUND_VOICE_PLAYING;
    }
}
