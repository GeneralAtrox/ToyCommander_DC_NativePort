#include "game.h"

/* Sets the part's pitch to a random offset within its pitch range, starting at its minimum pitch. */
void SoundPart_RandomizePitch(SoundPart *part)
{
    f32 roll;
    f32 range;
    f32 scaled;
    f32 step;

    roll = (f32)rand();
    range = SOUND_PART_PITCH_RANGE(part);
    scaled = range * roll;
    step = 3.0518509e-05f * scaled;
    SOUND_PART_PITCH(part) = step + SOUND_PART_PITCH_MIN(part);
}
