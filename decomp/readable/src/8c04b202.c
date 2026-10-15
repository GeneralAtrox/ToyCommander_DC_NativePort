#include "game.h"

/* Stops the playing voice with this handle, if there is one. */
void Sound_Stop(s32 handle)
{
    SoundVoice *voice = Sound_FindVoice(handle);

    if (voice != 0) {
        SoundVoice_Stop(voice);
    }
}
