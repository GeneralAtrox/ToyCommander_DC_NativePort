#include "game.h"

/* fabs: clears the sign bit only, so a NaN or -0.0 keeps its other bits. */
static f32 abs_f32(f32 x)
{
    union {
        u32 bits;
        f32 value;
    } v;

    v.value = x;
    v.bits &= 0x7fffffffu;
    return v.value;
}

/* Doppler pitch shift, in semitones, of a voice heard by the listener: 12 * log2 of the frequency ratio, with the
 * ratio clamped to 0.25..4. Zero when the voice has no position, is too close, or the ratio is near 1.
 * The tests are written as !(x > limit) so that a NaN also gives zero. */
f32 SoundVoice_DopplerShift(const SoundVoice *v)
{
    f32 distance;
    f32 scale;
    f32 source_speed;
    f32 listener_speed;
    f32 denom;
    f32 ratio;

    if (v->has_pos == 0) {
        return 0.0f;
    }

    distance = SOUND_VOICE_DIST(v)[0];
    if (!(distance > 0.01f)) {
        return 0.0f;
    }

    VecAcc_Load(SOUND_VOICE_VIEW_POS(v));
    scale = g_soundDopplerScale / distance;
    source_speed = VecAcc_Dot(SOUND_VOICE_VEL(v));
    denom = SOUND_SPEED - source_speed * scale;
    if (!(denom > 0.049999997f)) {
        return 0.0f;
    }

    listener_speed = VecAcc_Dot(&g_listenerVel);
    ratio = sh4_fmac(scale, listener_speed, SOUND_SPEED) / denom;
    ratio = abs_f32(ratio);
    if (ratio < 0.25f) {
        ratio = 0.25f;
    } else if (ratio > 4.0f) {
        ratio = 4.0f;
    }

    if (!(abs_f32(ratio - 1.0f) > 0.0009999999f)) {
        return 0.0f;
    }

    /* 39.863136 = 12 / log10(2): log10 of the ratio, converted to semitones. */
    return log10f(ratio) * 39.863136f;
}
