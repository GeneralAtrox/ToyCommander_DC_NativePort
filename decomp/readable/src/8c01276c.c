#include "game.h"

/* Shortest signed step from 'from' to 'to' on the 16-bit angle circle (65536 units per turn). */
static s32 AngleDelta(s32 from, s32 to)
{
    s32 delta;

    delta = (s32)((u32)to - (u32)from);
    if (delta > 32768) {
        delta = (s32)((u32)delta - 65536u);
    } else if (delta < -32768) {
        delta = (s32)((u32)delta + 65536u);
    }
    return delta;
}

/* Lerps pitch and yaw from 'from' to 'to' by t along the shortest way round; returns t. */
f32 CamAngles_Lerp(s32 *out_pitch, s32 *out_yaw, s32 from_pitch, s32 from_yaw, s32 to_pitch, s32 to_yaw, f32 t)
{
    f32 pitch;
    f32 yaw;

    pitch = (f32)from_pitch + t * (f32)AngleDelta(from_pitch, to_pitch);
    *out_pitch = sh4_ftrc(pitch);

    yaw = (f32)from_yaw + t * (f32)AngleDelta(from_yaw, to_yaw);
    *out_yaw = sh4_ftrc(yaw);

    return t;
}
