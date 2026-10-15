#include "game.h"

/* The sample a part plays: a pointer at offset 4 of the part, not named in SoundPart. */
static LibSoundSample *SoundPart_GetSample(const SoundPart *part)
{
    return *(LibSoundSample **)((const u8 *)part + 4);
}

/* Releases every part's sample, then frees the parts array and the definition itself. */
void SoundDef_Free(SoundDef *def)
{
    const SoundPart *parts;
    s32 index;

    if (def == NULL) {
        return;
    }
    parts = def->parts;
    for (index = def->count - 1; index >= 0; index--) {
        SoundSample_Release(SoundPart_GetSample(&parts[index]));
    }
    Mem_FreeAligned((void *)def->parts);
    Mem_FreeAligned(def);
}
