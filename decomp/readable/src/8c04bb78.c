#include "game.h"

/* Polls a playing voice. Channel handles that have finished are dropped; once no part is busy or still
 * playing, the voice is cleared. Returns 1 while the voice is in use, 0 when it is free or was just cleared. */
s32 SoundVoice_Poll(SoundVoice *v)
{
    const SoundPart *parts;
    u32 last;
    u32 i;
    s32 idle = 1;

    if (v->state != SOUND_VOICE_PLAYING) {
        return 0;
    }
    if (v->busy != 0) {
        return 1;
    }
    if (v->age == 0) {
        return 1;
    }

    /* The index of the last part, as 32-bit guest offsets give it (the part and handle strides wrap at 2^32, so only
     * the low 30 bits count). The walk runs only while the handle address stays below the top of the 32-bit space. */
    parts = v->parts;
    last = ((u32)v->part_count - 1u) & 0x3fffffffu;
    if (last < 0x1cc00000u) {
        for (i = last; ; i--) {
            if (parts[i].unknown_02 == 0) {
                idle = 0;
            }
            if (v->handles[i] != -1) {
                if (SoundHandle_IsPlaying((u32)v->handles[i]) == 0) {
                    v->handles[i] = -1;
                } else {
                    idle = 0;
                }
            }
            if (i == 0) {
                break;
            }
        }
    }

    if (idle == 0) {
        return 1;
    }
    /* 156 is the size of the voice in the guest layout, not sizeof on the host. */
    (void)Mem_Zero(v, 156);
    return 0;
}
