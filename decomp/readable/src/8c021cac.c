#include "game.h"

/* Stops the sound instance identified by handle; a zero handle means no sound is playing. */
void Sound_StopFollow(s32 handle)
{
    if (handle == 0) {
        return;
    }
    Sound_Stop(handle);
}
