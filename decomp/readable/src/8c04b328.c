#include "game.h"

/* Sets the volume and pitch of a sound part at intensity x. Without an envelope the part's own volume and pitch
 * offset (fields at +0x30 and +0x34, not declared in SoundPart) apply. With one, the volume and pitch offset are
 * interpolated between the two envelope points around x; x outside the envelope silences the part. */
void SoundPart_Evaluate(const SoundPart *part, f32 *volume, f32 *pitch, f32 x)
{
    const SoundEnvPoint *points = SOUND_PART_POINTS(part);
    u32 count = SOUND_PART_POINT_COUNT(part);
    f32 volume_out = *(const f32 *)((const u8 *)part + 0x30);
    f32 pitch_offset = *(const f32 *)((const u8 *)part + 0x34);
    u32 i;

    if ((part->flags & SOUND_PART_ENVELOPE) != 0 && count > 1) {
        if (points[0].x > x || x > points[count - 1].x) {
            *volume = 0.0f;
            *pitch = SOUND_PART_PITCH(part);
            return;
        }

        for (i = 1; i < SOUND_PART_POINTS_MAX; i++) {
            const SoundEnvPoint *lo = &points[i - 1];
            const SoundEnvPoint *hi = &points[i];
            f32 span;
            f32 t;

            if (x > hi->x) {
                continue;
            }

            volume_out = lo->volume;
            pitch_offset = lo->pitch;
            span = hi->x - lo->x;
            if (span == 0.0f) {
                break;
            }

            t = (x - lo->x) / span;
            volume_out = t * (hi->volume - lo->volume) + lo->volume;
            pitch_offset = t * (hi->pitch - lo->pitch) + lo->pitch;
            break;
        }
    }

    *volume = volume_out;
    *pitch = SOUND_PART_PITCH(part) + pitch_offset;
}
