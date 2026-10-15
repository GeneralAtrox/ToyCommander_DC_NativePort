#include "game.h"

/* A joint angle scaled by scale, truncated to a 16-bit angle. */
static s16 ScaleAngle(f32 scale, s16 angle)
{
    return (s16)sh4_ftrc(scale * (f32)angle);
}

/* out = base + delta * scale for the position and the three angles. The unknown word and the scale of the
   pose are left as they are. */
void JointPose_AddScaled(JointPose *out, const JointPose *base, const JointPose *delta, f32 scale)
{
    out->pos.x = base->pos.x + scale * delta->pos.x;
    out->pos.y = base->pos.y + scale * delta->pos.y;
    out->pos.z = base->pos.z + scale * delta->pos.z;

    out->rot_x = (s16)(base->rot_x + ScaleAngle(scale, delta->rot_x));
    out->rot_y = (s16)(base->rot_y + ScaleAngle(scale, delta->rot_y));
    out->rot_z = (s16)(base->rot_z + ScaleAngle(scale, delta->rot_z));
}
