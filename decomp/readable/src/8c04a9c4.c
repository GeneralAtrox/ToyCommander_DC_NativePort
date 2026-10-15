#include "game.h"

/* Returns the sound sample named by list entry index. If the entry does not name a sample, the sample is
 * looked up again by the entry's file name (the part after the directories). */
s32 StrList_FindFile(s32 index, const StrList *names)
{
    const char *name;
    LibSoundSample *sample;

    name = StrList_Get(names->data, names->size, index);
    sample = SoundSample_Acquire(name);
    if (sample == NULL) {
        name = Path_GetFileName(name);
        sample = SoundSample_Acquire(name);
    }
    return (s32)(uintptr_t)sample;
}
