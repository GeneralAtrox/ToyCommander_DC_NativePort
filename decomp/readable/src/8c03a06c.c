#include "game.h"

/* Turns each steered wheel: its aim node steps toward the steering angle (scaled by the wheel's negative or
 * positive limit), and the wheel's joint takes the angle the node steps to. */
void Unit_SteerWheels(f32 steer, Entity *e)
{
    UnitExt *unit = e->ext.unit;
    UnitDef *def = unit->def;
    JointPose *poses;
    UnitSlots *slots;
    const UnitSteerJoint *steer_joint;
    AimNode *node;
    s32 count;

    if (def == NULL) {
        return;
    }
    if (def->steer_count == 0) {
        return;
    }

    poses = Entity_GetJointPoses(e);
    slots = unit->slots_info;
    steer_joint = def->steer;
    count = def->steer_count;
    node = slots->steer;

    for (; count > 0; count--) {
        JointPose *pose = &poses[1 + steer_joint->joint];
        f32 scaled;
        s32 target;

        pose->rot_y = (s16)AimNode_Step(node);

        if (0.0f > steer) {
            scaled = (f32)steer_joint->angle_neg * steer;
        } else {
            scaled = -((f32)steer_joint->angle_pos * steer);
        }
        target = sh4_ftrc(scaled);
        AimNode_SetTarget(node, 0x8000, (u32)(s16)target);

        node++;
        steer_joint++;
    }
}
