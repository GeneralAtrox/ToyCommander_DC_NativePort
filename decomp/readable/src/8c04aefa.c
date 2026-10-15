#include "game.h"

/* Resolves the sample reference of each part in place. If one fails, on_fail undoes the parts resolved before it
 * and the result is 0. Otherwise the part volumes are scaled and the result is 1. */
s32 SoundDef_ResolveSamples(SoundDef *def, SoundSampleResolveFn resolve, const void *ctx, SoundResolveFailFn on_fail)
{
    s32 index;

    for (index = 0; index < def->count; index++) {
        SoundPart *part = (SoundPart *)def->parts + index;
        u32 *sample_ref = (u32 *)((u8 *)part + 0x04); /* not declared in SoundPart */
        LibSoundSample *sample = resolve((s32)*sample_ref, ctx);

        *sample_ref = (u32)(uintptr_t)sample;
        if (sample == NULL) {
            if (on_fail != NULL) {
                on_fail(index, def);
            }
            return 0;
        }
    }

    SoundDef_ScaleVolumes(def);
    return 1;
}
