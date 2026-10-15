#include "game.h"

/* Steps one axis of an aim joint toward its target. angle is the joint pose angle the axis drives. When the
 * stepped value differs from it, the entity is flagged as posed and the angle takes a second step's value. */
static void Entity_StepAimAxis(Entity *e, s16 *angle, AimAxis *axis)
{
    s16 stepped;

    stepped = (s16)AimNode_Step(&axis->node);
    if (*angle == stepped) {
        return;
    }
    e->event_flags |= ENTITY_EVENT_POSE;
    *angle = (s16)AimNode_Step(&axis->node);
}

/* Moves an entity's aim joint toward its target: yaw drives the rot_y of its joint pose, pitch the rot_x. */
void Entity_ApplyAimJoint(Entity *e, AimJoint *joint)
{
    JointPose *poses;

    if ((joint->flags & (AIM_PITCH | AIM_YAW)) == 0) {
        return;
    }

    poses = Entity_GetJointPoses(e);
    if ((joint->flags & AIM_YAW) != 0) {
        Entity_StepAimAxis(e, &poses[1 + joint->yaw.pivot_point].rot_y, &joint->yaw);
    }
    if ((joint->flags & AIM_PITCH) != 0) {
        Entity_StepAimAxis(e, &poses[1 + joint->pitch.pivot_point].rot_x, &joint->pitch);
    }
}
