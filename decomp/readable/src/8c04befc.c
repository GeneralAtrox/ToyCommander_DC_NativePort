#include "game.h"

/* Makes a paused voice play again. Other states are left alone. */
void SoundVoice_Resume(SoundVoice *v)
{
    if (v->state == SOUND_VOICE_PAUSED) {
        v->state = SOUND_VOICE_PLAYING;
    }
}
