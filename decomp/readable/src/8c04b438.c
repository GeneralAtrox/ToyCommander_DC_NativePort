#include "game.h"

/* fabs: clear the sign bit, so NaN inputs match the FPU result bit for bit. */
static f32 fabs_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } bits;
    bits.f = x;
    bits.u &= 0x7fffffffu;
    return bits.f;
}

/* Stereo pan of a voice for one listener: SOUND_PAN_CENTER when unplaced or too close to call, else
 * 127 minus the size of the view angle. The angle is atan2 of the accumulator's x and z (fr14, fr12). */
s32 SoundVoice_ComputePan(const SoundVoice *v, s32 listener)
{
    f32 *distances;
    f32 margin;
    f32 angle;
    s32 angle_units;
    s32 pan;

    if (v->has_pos == 0u) {
        return SOUND_PAN_CENTER;
    }

    VecAcc_Load(&SOUND_VOICE_VIEW_POS(v)[listener]);

    distances = SOUND_VOICE_DIST(v);
    margin = distances[listener] - fabs_bits(sh4_fr(13));
    if (margin < 1.0f) {
        return SOUND_PAN_CENTER;
    }

    /* 10430.378 = 65536 / (2 * pi): radians to binary angle units */
    angle = Math_Atan2(sh4_fr(12), sh4_fr(14));
    angle_units = sh4_ftrc(angle * 10430.378f);

    pan = SOUND_VOLUME_MAX - (Math_AbsInt(angle_units) >> 8);
    if (pan < 0) {
        pan = 0;
    }
    return pan;
}
