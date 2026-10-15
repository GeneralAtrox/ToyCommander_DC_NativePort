#include "game.h"

/* Turns the unit's roll node toward the roll input (scaled to a 16-bit angle), or only steps it when hold is set.
 * The node's angle is written to the body's roll joint (pose 1, rot_z) either way. */
void Unit_UpdateRoll(Entity *e, s32 hold)
{
    UnitExt *unit;
    AimNode *roll_node;
    JointPose *poses;
    JointPose *body_pose;
    f32 roll_input;
    f32 roll_scaled;
    s32 roll_target;
    s16 current_angle;
    s16 turn;

    unit = ENTITY_UNIT(e);
    roll_node = UNIT_ROLL_NODE(unit);
    poses = Entity_GetJointPoses(e);
    body_pose = poses + 1;

    if (hold != 0) {
        body_pose->rot_z = (s16)AimNode_Step(roll_node);
        return;
    }

    roll_input = ENTITY_EXT_F15C(unit);
    roll_scaled = roll_input * 8192.0f;
    roll_target = sh4_ftrc(roll_scaled);

    body_pose->rot_z = (s16)AimNode_Step(roll_node);

    /* Read after the step: the node's current angle is what the turn is measured from. */
    current_angle = (s16)roll_node->current;
    turn = (s16)(roll_target - current_angle);
    AimNode_SetTarget(roll_node, Math_AbsInt(turn) + 0x2000, (u32)roll_target);
}
