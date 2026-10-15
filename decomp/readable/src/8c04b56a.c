#include "game.h"

/* Stops the channel of part index of a voice, if it is playing. */
static void SoundVoice_StopPart(SoundVoice *v, s32 index)
{
    s32 handle = v->handles[index];

    if (handle == -1) {
        return;
    }
    SoundHandle_Stop((u32)handle);
    v->handles[index] = -1;
}

/* Starts, retunes or stops the channel of each part of a voice from its envelope, distance, pan and Doppler shift. */
void SoundVoice_UpdateChannels(SoundVoice *v, f32 gain)
{
    u32 wasStarted;
    u32 panDone = 0;
    u32 dopplerDone = 0;
    u32 audible;
    f32 volume = 0.0f;
    f32 pitch = 0.0f;
    f32 dopplerShift = 0.0f;
    s32 pan = 0;
    s32 i;

    wasStarted = v->age != 0;
    if (!wasStarted) {
        v->age = g_gameTime;
    }

    for (i = 0; i < v->part_count; i++) {
        SoundPart *part = (SoundPart *)&v->parts[i];
        s32 handle = v->handles[i];

        if (handle == -1) {
            if (wasStarted && v->busy == 0 && SOUND_PART_ONESHOT(part) != 0) {
                continue;
            }
            SoundPart_RandomizePitch(part);
        }

        SoundPart_Evaluate(part, &volume, &pitch, v->intensity);
        volume = volume * gain;
        audible = !(volume < 1.0f);
        if (audible && wasStarted) {
            volume = volume * SoundPart_DistanceGain(part, v, 0);
            audible = !(volume < 1.0f);
        }
        if (!audible) {
            SoundVoice_StopPart(v, i);
            continue;
        }

        if (!panDone) {
            pan = SoundVoice_ComputePan(v, 0);
            panDone = 1;
        }
        if (!dopplerDone) {
            dopplerShift = SoundVoice_DopplerShift(v);
            dopplerDone = 1;
        }
        pitch = pitch + dopplerShift;

        if (handle == -1) {
            v->handles[i] = (s32)Sound_PlaySample(SOUND_PART_SAMPLE(part), (s32)sh4_ftrc(volume), pan,
                                                  SOUND_PART_ONESHOT(part), pitch);
        } else {
            SoundHandle_SetPitch((u32)handle, pitch);
            SoundHandle_SetVolume((u32)handle, (s32)sh4_ftrc(volume));
            SoundHandle_SetPan((u32)handle, pan);
        }
    }
}
