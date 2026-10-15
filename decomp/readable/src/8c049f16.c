#include "game.h"

/* Releases a sound RAM block back to the audio heap. */
void SoundRam_Free(void *data)
{
    amHeapFree(data);
}
