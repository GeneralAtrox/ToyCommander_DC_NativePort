#include "game.h"

/* Points the def's parts at the table stored right after its header, then
 * resolves every part's sample through World_GetSoundSample. */
void SoundDef_BindWorldSamples(SoundDef *def)
{
    def->parts = (const SoundPart *)((u8 *)def + 12u);
    (void)SoundDef_ResolveSamples(def, (SoundSampleResolveFn)World_GetSoundSample, NULL, NULL);
}
