#include "game.h"

/* Updates every aim joint of an entity, in list order. */
void Entity_UpdateAimJoints(Entity *ent)
{
    s32 count;
    AimJoint **joints;
    s32 i;

    count = ent->aim_joint_count;
    if (count <= 0) {
        return;
    }
    joints = ent->aim_joints;
    for (i = 0; i < count; i++) {
        Aim_UpdateJoint(ent, joints[i], 0.0f, 0.0f, 0.0f, 0.0f);
    }
}
