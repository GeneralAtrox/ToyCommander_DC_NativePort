#include "game.h"

/* Pauses the playing sound with this handle, if there is one. */
void Sound_Pause(s32 handle)
{
    SoundVoice *voice;

    voice = Sound_FindVoice(handle);
    if (voice != NULL) {
        SoundVoice_Pause(voice);
    }
}
