#include "game.h"

/* Uploads the sample data that follows the sample table to sound RAM, then rebases each sample's data
 * from a bank offset to its sound RAM address. Returns the sample count, or 0 when no data is left. */
s32 SoundBank_Upload(SoundBank *bank, s32 size)
{
    s32 count;
    void *cursor;
    u32 remaining;
    s32 i;

    count = bank->count;
    cursor = &bank->samples[count];
    remaining = (u32)size - (u32)(sizeof(bank->count) + count * sizeof(LibSoundSample));
    SoundRam_Upload(&cursor, &remaining);
    if (remaining == 0u) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        bank->samples[i].data = (void *)((uintptr_t)bank->samples[i].data + (uintptr_t)cursor);
    }
    return count;
}
