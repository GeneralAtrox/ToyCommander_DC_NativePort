#include "game.h"

/* Stops the channels of a playing or paused voice, then clears the whole voice. A handle of -1 is a part that
 * was never started, so it is skipped. */
void SoundVoice_Stop(SoundVoice *v)
{
    s32 i;
    s32 handle;

    if (v->state != SOUND_VOICE_FREE) {
        i = 0;
        while (i < v->part_count) {
            handle = v->handles[i];
            if (handle != -1) {
                SoundHandle_Stop((u32)handle);
                v->handles[i] = -1;
            }
            i = i + 1;
        }
    }

    Mem_Zero(v, 156u);
}
