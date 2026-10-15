#include "game.h"

/* Plays a sound on a free voice of g_soundVoices. Returns the voice's handle, or 0 when nothing is played
 * (sound disabled, no sound def, or no voice free). */
s32 Sound_Play(const SoundDef *def, const Vec3 *pos, SoundPosFn pos_fn, void *cb_arg, f32 intensity, s32 allow_steal)
{
    SoundVoice *voice;
    s32 voice_index;
    s32 part_count;
    s32 i;
    const SoundPart *part;

    if (g_soundEnabled == 0u || def == NULL) {
        return 0;
    }

    sh4_set_r(4, (u32)(uintptr_t)def);
    sh4_set_r(5, (u32)(uintptr_t)pos);
    sh4_set_r(6, (u32)(uintptr_t)pos_fn);
    sh4_set_r(7, (u32)(uintptr_t)cb_arg);
    sh4_set_fr(4, intensity);
    voice_index = Sound_AllocVoice();
    if (voice_index < 0) {
        return 0;
    }

    voice = &g_soundVoices[voice_index];
    voice->part_count = def->count;
    voice->parts = def->parts;
    voice->busy = 0;

    part_count = def->count;
    for (i = 0; i < part_count; i++) {
        part = &def->parts[i];
        if (allow_steal == 0 && ((part->flags & SOUND_PART_LOOP) != 0u || part->unknown_02 == 0)) {
            voice->busy = 1;
        }
        voice->handles[i] = -1;
    }

    voice->age = 0;
    voice->state = 1;
    if (pos == NULL) {
        voice->has_pos = 0;
    } else {
        voice->pos = *pos;
        voice->has_pos = 1;
    }

    voice->unknown_24 = 0;
    voice->unknown_28 = 0;
    voice->unknown_2c = 0;
    voice->intensity = intensity;
    voice->pos_fn = pos_fn;
    voice->cb_arg = cb_arg;

    g_soundHandleSeq = g_soundHandleSeq + 1u;
    if (g_soundHandleSeq == 0u) {
        g_soundHandleSeq = 1u;
    }
    voice->handle = g_soundHandleSeq;
    return (s32)g_soundHandleSeq;
}
