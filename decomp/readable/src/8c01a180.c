#include "game.h"

/* The model point 'point' of body, in world space: a 0x34-byte record whose first 0x30 bytes are a Transform,
 * with its position offset by the body's position. */
static Transform aim_model_point_world(const RigidBody *body, s32 point)
{
    const Transform *model;
    Transform xf;

    model = (const Transform *)(body->model_points + (u32)point * 0x34u);
    xf = *model;
    xf.pos.x = xf.pos.x + body->xform.pos.x;
    xf.pos.y = xf.pos.y + body->xform.pos.y;
    xf.pos.z = xf.pos.z + body->xform.pos.z;
    return xf;
}

/* The muzzle point and the target, as vectors in the frame of the axis's pivot point. */
static void aim_axis_vectors(const RigidBody *body, const RigidBody *target_body, const Transform *pivot,
                             s32 muzzle_point, Transform *muzzle, Vec3 *muzzle_local, Vec3 *target_local)
{
    Transform_InvTransformPoint(target_local, pivot, &target_body->xform.pos);
    (void)RigidBody_GetPointTransform(muzzle, body, muzzle_point);
    Transform_InvTransformPoint(muzzle_local, pivot, &muzzle->pos);
}

/* An angle as a signed 16-bit binary angle. */
static s32 aim_signed_angle16(u32 angle)
{
    s32 value;

    value = (s32)(angle & 0xffffu);
    if (value > 0x8000) {
        value = value - 0x10000;
    }
    return value;
}

static s32 aim_clamp(s32 value, s32 lo, s32 hi)
{
    if (value > hi) {
        return hi;
    }
    if (value < lo) {
        return lo;
    }
    return value;
}

/* Turns the driven axes of an aim joint toward its target. Without a target both axes are set to angle 0.
 * Angles are binary angles; 10430.378 is 0x10000 / 2pi, the scale from the aim angle in radians. */
void Aim_UpdateJoint(Entity *ent, AimJoint *joint, f32 unused_fr4, f32 unused_fr5, f32 unused_fr6, f32 unused_fr7)
{
    RigidBody *body;
    RigidBody *target_body;
    Transform yaw_pivot;
    Transform scratch_b;    /* the yaw muzzle transform, then the pitch pivot (the same frame slot) */
    Transform pitch_muzzle;
    Vec3 muzzle_local;
    Vec3 target_local;
    f32 turn;
    s32 step;
    s32 clamped;
    u32 angle;

    (void)unused_fr4;
    (void)unused_fr5;
    (void)unused_fr6;
    (void)unused_fr7;

    if ((joint->flags & AIM_HAS_TARGET) == 0u) {
        if ((joint->flags & AIM_YAW) != 0u) {
            AimNode_SetTarget(&joint->yaw.node, (s32)joint->yaw.node_arg, 0u);
        }
        if ((joint->flags & AIM_PITCH) != 0u) {
            AimNode_SetTarget(&joint->pitch.node, (s32)joint->pitch.node_arg, 0u);
        }
        return;
    }

    body = ent->body;
    target_body = joint->target->body;

    if ((joint->flags & AIM_YAW) != 0u) {
        yaw_pivot = aim_model_point_world(body, joint->yaw.pivot_point);
        sh4_set_fr(4, body->xform.pos.z);
        sh4_set_fr(5, yaw_pivot.pos.y);
        sh4_set_fr(6, yaw_pivot.pos.z);
        sh4_set_fr(7, yaw_pivot.pos.x);
        sh4_set_fr(8, body->xform.pos.x);
        sh4_set_fr(9, body->xform.pos.y);
        aim_axis_vectors(body, target_body, &yaw_pivot, joint->yaw.muzzle_point, &scratch_b, &muzzle_local,
                         &target_local);
        turn = Aim_YawAngle(&muzzle_local, &target_local);
        turn = turn * 10430.378f;
        step = sh4_ftrc(turn);
        angle = (u32)joint->yaw.node.current + (u32)step;
        if ((joint->flags & AIM_CLAMP_YAW) != 0u) {
            /* the yaw target is the negated, clamped angle */
            clamped = aim_clamp(aim_signed_angle16(0u - angle), joint->yaw.min, joint->yaw.max);
            angle = 0u - (u32)clamped;
            sh4_set_r(7, (u32)joint->yaw.max);
        }
        AimNode_SetTarget(&joint->yaw.node, (s32)joint->yaw.node_arg, angle);
    }

    if ((joint->flags & AIM_PITCH) != 0u) {
        scratch_b = aim_model_point_world(body, joint->pitch.pivot_point);
        sh4_set_fr(4, body->xform.pos.z);
        sh4_set_fr(5, scratch_b.pos.y);
        sh4_set_fr(6, scratch_b.pos.x);
        sh4_set_fr(7, scratch_b.pos.z);
        sh4_set_fr(8, body->xform.pos.y);
        sh4_set_fr(9, body->xform.pos.x);
        aim_axis_vectors(body, target_body, &scratch_b, joint->pitch.muzzle_point, &pitch_muzzle, &muzzle_local,
                         &target_local);
        turn = Aim_PitchAngle(&muzzle_local, &target_local);
        turn = turn * 10430.378f;
        step = sh4_ftrc(turn);
        angle = (u32)joint->pitch.node.current + (u32)step;
        if ((joint->flags & AIM_CLAMP_PITCH) != 0u) {
            clamped = aim_clamp(aim_signed_angle16(angle), joint->pitch.min, joint->pitch.max);
            angle = (u32)clamped;
            sh4_set_r(7, (u32)joint->pitch.max);
        }
        AimNode_SetTarget(&joint->pitch.node, (s32)joint->pitch.node_arg, angle);
    }
}
