#include "game.h"

/* Applies every aim joint of the entity, in list order. */
void Entity_ApplyAimJoints(Entity *e)
{
    s32 count = e->aim_joint_count;
    struct AimJoint **joints;
    s32 i;

    if (count <= 0) {
        return;
    }
    joints = e->aim_joints;
    for (i = 0; i < count; i++) {
        Entity_ApplyAimJoint(e, joints[i]);
    }
}
