#include "game.h"

/* Blends one 16-bit angle: each input is scaled by its weight and truncated to an integer, and the sum is kept
 * in 16 bits. */
static s16 blend_angle(s16 angle_a, f32 weight_a, s16 angle_b, f32 weight_b)
{
    s32 part_a = sh4_ftrc(weight_a * (f32)angle_a);
    s32 part_b = sh4_ftrc(weight_b * (f32)angle_b);

    return (s16)((u32)part_a + (u32)part_b);
}

/* out = a * weight_a + b * (1 - weight_a) for the position, the angles and the scale. unknown_12 is not touched. */
void JointPose_Blend(JointPose *out, const JointPose *a, const JointPose *b, f32 weight_a)
{
    f32 weight_b = 1.0f - weight_a;

    out->pos.x = b->pos.x * weight_b + a->pos.x * weight_a;
    out->pos.y = b->pos.y * weight_b + a->pos.y * weight_a;
    out->pos.z = b->pos.z * weight_b + a->pos.z * weight_a;
    out->rot_x = blend_angle(a->rot_x, weight_a, b->rot_x, weight_b);
    out->rot_y = blend_angle(a->rot_y, weight_a, b->rot_y, weight_b);
    out->rot_z = blend_angle(a->rot_z, weight_a, b->rot_z, weight_b);
    out->scale = sh4_fmac(weight_a, a->scale, b->scale * weight_b);
}
