#include "game.h"

/* Frees the sample data of a sound bank's first sample through the audio heap. */
void SoundBank_Free(SoundBank *bank)
{
    amHeapFree(bank->samples[0].data);
}
