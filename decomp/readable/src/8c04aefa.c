#include "game.h"

/* Resolves every part's sample reference in place. On the first part that fails to resolve, on_fail (if any) undoes
 * the parts resolved before it and the result is 0; otherwise the volumes are scaled and the result is 1. */
s32 SoundDef_ResolveSamples(SoundDef *def, SoundSampleResolveFn resolve, const void *ctx, SoundResolveFailFn on_fail)
{
    s32 i;

    for (i = 0; i < def->count; i++) {
        SoundPart *part = (SoundPart *)def->parts + i;
        LibSoundSample *sample;

        sample = resolve((s32)(uintptr_t)part->sample, ctx);
        part->sample = sample;
        if (sample == NULL) {
            if (on_fail != NULL) {
                on_fail(i, def);
            }
            return 0;
        }
    }

    SoundDef_ScaleVolumes(def);
    return 1;
}
