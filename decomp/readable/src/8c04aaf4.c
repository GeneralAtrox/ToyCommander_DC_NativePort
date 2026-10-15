#include "game.h"

/* Frees a sample's sound RAM data (if it has any), then the sample struct itself. NULL is ignored. */
void SoundSample_Free(LibSoundSample *sample)
{
    void *data;

    if (sample == NULL) {
        return;
    }
    data = sample->data;
    if (data != NULL) {
        SoundRam_Free(data);
    }
    Mem_FreeAligned(sample);
}
