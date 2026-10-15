#include "game.h"

/* Releases the cache entry of each sample played by the first count parts of def. */
void SoundDef_ReleaseSamples(s32 count, SoundDef *def)
{
    s32 part_index;

    for (part_index = 0; part_index < count; part_index++) {
        /* The entry sits at +0x04 of the part; SoundPart has no field for it yet. */
        s32 sample_entry = *(const s32 *)((const u8 *)&def->parts[part_index] + 0x04);

        if (sample_entry != 0) {
            Lib_CacheRelease(&g_soundSampleCache, sample_entry);
        }
    }
}
