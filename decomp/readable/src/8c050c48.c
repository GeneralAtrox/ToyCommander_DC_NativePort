#include "game.h"

/* Angle step: the change from 'from' to 'to' scaled by t, truncated to whole units, added back to 'from'. */
static s16 lerp_angle(s16 from, s16 to, f32 t)
{
    s16 delta = (s16)(to - from);
    s16 step = (s16)sh4_ftrc(t * (f32)delta);

    return (s16)(from + step);
}

/* Angle scaled by t from zero (no start pose). */
static s16 scale_angle(s16 angle, f32 t)
{
    return (s16)sh4_ftrc(t * (f32)angle);
}

/* Blends the pose 'from' towards 'to' by t into out. With no 'from', scales 'to' by t instead.
 * Returns t. */
f32 JointPose_Lerp(JointPose *out, const JointPose *from, const JointPose *to, f32 t)
{
    if (from != NULL) {
        out->pos.x = from->pos.x + (to->pos.x - from->pos.x) * t;
        out->pos.y = from->pos.y + (to->pos.y - from->pos.y) * t;
        out->pos.z = from->pos.z + (to->pos.z - from->pos.z) * t;
        out->rot_x = lerp_angle(from->rot_x, to->rot_x, t);
        out->rot_y = lerp_angle(from->rot_y, to->rot_y, t);
        out->rot_z = lerp_angle(from->rot_z, to->rot_z, t);
        out->scale = from->scale + (to->scale - from->scale) * t;
        return t;
    }

    out->pos.x = to->pos.x * t;
    out->pos.y = to->pos.y * t;
    out->pos.z = to->pos.z * t;
    out->rot_x = scale_angle(to->rot_x, t);
    out->rot_y = scale_angle(to->rot_y, t);
    out->rot_z = scale_angle(to->rot_z, t);
    /* 0.0f + keeps a zero result positive, as the original does. */
    out->scale = 0.0f + t * to->scale;
    return t;
}
