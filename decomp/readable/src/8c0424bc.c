#include "game.h"

/* Pitch of v in 16-bit angle units (65536 per turn): atan2(v.y, |v|), scaled. */
static s32 Vec3_PitchUnits(const Vec3 *v)
{
    f32 length;
    f32 pitch;

    length = sh4_fsqrt_rm(Vec3_LengthSq(v));
    pitch = Math_Atan2(v->y, length) * 10430.378f;
    return sh4_ftrc(pitch);
}

/* Pitch of the matrix's forward axis (its third column) minus the pitch of dir, in 16-bit angle units. */
s32 Mat3_PitchTo(const Mat3 *m, const Vec3 *dir)
{
    Vec3 forward;
    s32 forward_pitch;
    s32 dir_pitch;

    forward.x = m->row[0].z;
    forward.y = m->row[1].z;
    forward.z = m->row[2].z;

    forward_pitch = Vec3_PitchUnits(&forward);
    dir_pitch = Vec3_PitchUnits(dir);
    return (s32)((u32)forward_pitch - (u32)dir_pitch);
}
