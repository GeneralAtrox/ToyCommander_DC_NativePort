#include "game.h"

/* Gain of a sound part for one listener: full volume up to the near distance, silent from the far distance,
 * and linear in between. */
f32 SoundPart_DistanceGain(const SoundPart *part, const SoundVoice *v, s32 listener)
{
    f32 dist = SOUND_VOICE_DIST(v)[listener];
    f32 near_range = SOUND_PART_NEAR(part);
    f32 far_range;

    if (!(dist > near_range)) {
        return 1.0f;
    }
    far_range = SOUND_PART_FAR(part);
    if (!(far_range > dist)) {
        return 0.0f;
    }
    if (!(far_range > near_range)) {
        return 1.0f;
    }
    return (far_range - dist) / (far_range - near_range);
}
