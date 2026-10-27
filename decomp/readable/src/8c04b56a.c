#include "game.h"

/* Updates the channels of a voice: a part that becomes audible starts its sample (or retunes the channel it already
 * plays), and a part that falls silent stops its channel. The volume is the envelope value times gain, times the
 * distance gain for a positioned voice. */
void SoundVoice_UpdateChannels(SoundVoice *v, f32 gain)
{
    const SoundPart *part;
    s32 i;
    s32 handle;
    s32 wasStarted;
    s32 audible;
    s32 pan = 0;
    s32 panKnown = 0;
    s32 dopplerKnown = 0;
    f32 volume;
    f32 pitch;
    f32 distanceGain;
    f32 dopplerShift = 0.0f;

    wasStarted = v->age != 0;
    if (!wasStarted) {
        v->age = g_gameTime;
    }

    for (i = 0; i < v->part_count; i++) {
        part = &v->parts[i];
        handle = v->handles[i];
        if (handle == -1) {
            /* A one-shot part that already played is not started again. */
            if (wasStarted && v->busy == 0 && SOUND_PART_ONESHOT(part) != 0) {
                continue;
            }
            SoundPart_RandomizePitch((SoundPart *)part);
        }

        SoundPart_Evaluate(part, &volume, &pitch, v->intensity);
        volume = volume * gain;
        /* Written as !(x < 1) so that a NaN volume counts as audible, as the original's compare does. */
        audible = !(volume < 1.0f);
        /* The distance gain applies from the voice's first update on, as soon as it has a position. */
        if (audible && v->has_pos != 0) {
            distanceGain = SoundPart_DistanceGain(part, v, 0);
            volume = volume * distanceGain;
            audible = !(volume < 1.0f);
        }

        if (audible) {
            if (!panKnown) {
                pan = SoundVoice_ComputePan(v, 0);
                panKnown = 1;
            }
            if (!dopplerKnown) {
                dopplerShift = SoundVoice_DopplerShift(v);
                dopplerKnown = 1;
            }
            pitch = pitch + dopplerShift;
            if (handle == -1) {
                v->handles[i] = (s32)Sound_PlaySample(part->sample, (s32)sh4_ftrc(volume), pan,
                                                      SOUND_PART_ONESHOT(part), pitch);
            } else {
                SoundHandle_SetPitch((u32)handle, pitch);
                SoundHandle_SetVolume((u32)handle, (s32)sh4_ftrc(volume));
                SoundHandle_SetPan((u32)handle, pan);
            }
        } else if (handle != -1) {
            SoundHandle_Stop((u32)handle);
            v->handles[i] = -1;
        }
    }
}
