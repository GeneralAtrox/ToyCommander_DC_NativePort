#include "game.h"

/* Each listener's pan (SoundVoice_ComputePan, 64 is centre) adds to the left or right side. */
static void ListenerPanWeights(const SoundVoice *v, s32 listener_count, f32 *left_weight, f32 *right_weight)
{
    s32 listener;

    *left_weight = 0.0f;
    *right_weight = 0.0f;
    for (listener = 0; listener < listener_count; listener++) {
        s32 pan = SoundVoice_ComputePan(v, listener);

        if (pan < SOUND_PAN_CENTER) {
            *left_weight = *left_weight + 1.0f;
            if (pan > 0) {
                *right_weight = *right_weight + g_soundVolumeGain[2 * pan];
            }
        } else if (pan == SOUND_PAN_CENTER) {
            *left_weight = *left_weight + 1.0f;
            *right_weight = *right_weight + 1.0f;
        } else {
            *right_weight = *right_weight + 1.0f;
            if (pan < SOUND_VOLUME_MAX) {
                *left_weight = *left_weight + g_soundVolumeGain[2 * (128 - pan)];
            }
        }
    }
}

/* Stops the channel of part_index, if it has one. */
static void StopPartChannel(SoundVoice *v, s32 part_index)
{
    u32 handle = (u32)v->handles[part_index];

    if (handle == SOUND_HANDLE_NONE) {
        return;
    }
    SoundHandle_Stop(handle);
    v->handles[part_index] = (s32)SOUND_HANDLE_NONE;
}

/* Brings the channels of a voice up to date: each part plays on its own channel, with the volume, pan and pitch
 * for the voice's intensity and the listeners. A part too quiet to hear has its channel stopped. */
void SoundVoice_UpdateChannelsMulti(SoundVoice *v, s32 listener_count, f32 gain)
{
    SoundPart *parts = (SoundPart *)v->parts;
    s32 first_update = 0;
    s32 need_envelope = 1;
    s32 left_louder = 0;
    f32 left_weight = 0.0f;
    f32 right_weight = 0.0f;
    s32 i;

    if (v->age == 0) {
        first_update = 1;
        v->age = g_gameTime;
    }

    for (i = 0; i < v->part_count; i++) {
        SoundPart *part = &parts[i];
        u32 handle = (u32)v->handles[i];
        f32 part_volume;
        f32 part_pitch;
        f32 total_gain;
        f32 loud_gain;
        f32 quiet_gain;
        f32 dist_gain;
        s32 volume;
        s32 pan;
        s32 listener;

        if (handle == SOUND_HANDLE_NONE) {
            /* A part that is not playing starts on a new or busy voice, or when it loops. */
            if (!first_update && v->busy == 0 && SOUND_PART_ONESHOT(part) != 0) {
                continue;
            }
            SoundPart_RandomizePitch(part);
        }

        SoundPart_Evaluate(part, &part_volume, &part_pitch, v->intensity);
        part_volume = part_volume * gain;
        if (1.0f > part_volume) {
            StopPartChannel(v, i);
            continue;
        }

        if (v->has_pos == 0) {
            volume = sh4_ftrc(part_volume);
            pan = SOUND_PAN_CENTER;
        } else {
            total_gain = 0.0f;
            for (listener = 0; listener < listener_count; listener++) {
                dist_gain = SoundPart_DistanceGain(part, v, listener);
                total_gain = total_gain + g_soundVolumeGain[sh4_ftrc(part_volume * dist_gain)];
            }
            if (!(total_gain > 1e-6f)) {
                StopPartChannel(v, i);
                continue;
            }

            /* The left and right weights depend only on the voice and its listeners: computed once per call. */
            if (need_envelope) {
                ListenerPanWeights(v, listener_count, &left_weight, &right_weight);
                if (right_weight > left_weight) {
                    left_louder = 0;
                } else {
                    left_louder = 1;
                }
                need_envelope = 0;
            }
            if (left_louder) {
                loud_gain = total_gain * left_weight;
                quiet_gain = total_gain * right_weight;
            } else {
                loud_gain = total_gain * right_weight;
                quiet_gain = total_gain * left_weight;
            }

            volume = SOUND_VOLUME_MAX;
            if (loud_gain < 1.0f) {
                if (loud_gain > 1e-5f) {
                    volume = sh4_ftrc(sh4_fmac(26.666666f, log10f(loud_gain), 127.0f));
                    if (volume < 0) {
                        volume = 0;
                    }
                    quiet_gain = quiet_gain / loud_gain;
                } else {
                    volume = 0;
                }
            }
            if (volume <= 0) {
                StopPartChannel(v, i);
                continue;
            }

            pan = SOUND_PAN_CENTER;
            if (quiet_gain < 1.0f) {
                if (quiet_gain > 1e-5f) {
                    pan = sh4_ftrc(log10f(quiet_gain) * 13.333333f);
                } else {
                    pan = -SOUND_PAN_CENTER;
                }
                if (left_louder) {
                    pan = pan + SOUND_PAN_CENTER;
                    if (pan < 0) {
                        pan = 0;
                    }
                } else {
                    pan = SOUND_PAN_CENTER - pan;
                    if (pan > SOUND_VOLUME_MAX) {
                        pan = SOUND_VOLUME_MAX;
                    }
                }
            }
        }

        if (handle != SOUND_HANDLE_NONE) {
            SoundHandle_SetPitch(handle, part_pitch);
            SoundHandle_SetVolume(handle, volume);
            SoundHandle_SetPan(handle, pan);
        } else {
            v->handles[i] = (s32)Sound_PlaySample(SOUND_PART_SAMPLE(part), volume, pan, SOUND_PART_ONESHOT(part), part_pitch);
        }
    }
}
