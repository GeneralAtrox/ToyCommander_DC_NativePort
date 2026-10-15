#include "game.h"

/* The signed 16-bit step from current to target (angles wrap at a full turn). */
static s32 Angle_Error16(u32 target, s32 current)
{
    return (s16)(target - (u32)current);
}

/* Steers the body's roll node toward the steering input and its tilt node toward the forward acceleration, and
 * writes both current angles into the body pose. With hold set the nodes only step; their targets are kept. */
void Unit_UpdateRollAndTilt(Entity *e, s32 hold)
{
    UnitExt *unit = ENTITY_UNIT(e);
    RigidBody *body = e->body;
    AimNode *roll = UNIT_ROLL_NODE(unit);
    AimNode *tilt = UNIT_TILT_NODE(unit);
    JointPose *body_pose = Entity_GetJointPoses(e) + 1;
    Vec3 horizontal;
    f32 horizontal_speed_sq;
    f32 forward;
    f32 tilt_scale;
    u32 roll_target = 0u;
    u32 tilt_target;
    s32 roll_error;
    s32 tilt_error;

    if (hold != 0) {
        body_pose->rot_z = (s16)AimNode_Step(roll);
        body_pose->rot_x = (s16)AimNode_Step(tilt);
        return;
    }

    horizontal.x = body->dyn.velocity.x;
    horizontal.y = 0.0f;
    horizontal.z = body->dyn.velocity.z;
    horizontal_speed_sq = Vec3_LengthSq(&horizontal);

    /* Roll only while moving sideways-or-forward at a useful speed. */
    if (horizontal_speed_sq > 0.02f) {
        roll_target = (u32)sh4_ftrc(UNIT_STEER_INPUT(unit) * 4096.0f);
    }

    /* Tilt into the acceleration; braking uses its own scale. */
    forward = BODY_FWD_ACCEL(body);
    if (forward < 0.0f) {
        tilt_scale = BODY_TILT_SCALE_BACK(body);
        tilt_target = (u32)sh4_ftrc((forward * 4096.0f) / tilt_scale);
    } else {
        tilt_scale = BODY_TILT_SCALE_FWD(body);
        tilt_target = (u32)sh4_ftrc((forward * 2730.0f) / tilt_scale);
    }

    body_pose->rot_z = (s16)AimNode_Step(roll);
    roll_error = Angle_Error16(roll_target, roll->current);
    AimNode_SetTarget(roll, Math_AbsInt(roll_error) + 8192, roll_target);

    body_pose->rot_x = (s16)AimNode_Step(tilt);
    tilt_error = Angle_Error16(tilt_target, tilt->current);
    AimNode_SetTarget(tilt, Math_AbsInt(tilt_error) + 16384, tilt_target);
}
