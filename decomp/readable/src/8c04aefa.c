#include "game.h"

/* Calls a resolver with the four integer argument registers the original fills (r4..r7). */
static LibSoundSample *SoundDef_CallResolve(SoundSampleResolveFn resolve, s32 ref, const void *ctx,
                                            SoundResolveFailFn on_fail)
{
    typedef LibSoundSample *(*ResolveFn4)(s32 ref, const void *ctx, const void *ctx_again, SoundResolveFailFn fail);

    return ((ResolveFn4)resolve)(ref, ctx, ctx, on_fail);
}

/* Resolves every part's sample reference in place. On the first part that fails to resolve, on_fail (if any) undoes
 * the parts resolved before it and the result is 0; otherwise the volumes are scaled and the result is 1. */
s32 SoundDef_ResolveSamples(SoundDef *def, SoundSampleResolveFn resolve, const void *ctx, SoundResolveFailFn on_fail)
{
    s32 i;

    for (i = 0; i < def->count; i++) {
        SoundPart *part = (SoundPart *)def->parts + i;
        LibSoundSample *sample;

        sample = SoundDef_CallResolve(resolve, (s32)(uintptr_t)part->sample, ctx, on_fail);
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
