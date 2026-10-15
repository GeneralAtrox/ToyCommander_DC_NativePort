#include "game.h"

/* Returns the joint poses of an entity's body: the body's control word is either the pose array itself or the
 * animation whose poses it points into, as the entity's state flags say. NULL when it has neither. */
JointPose *Entity_GetJointPoses(Entity *e)
{
    RigidBody *body = e->body;
    u32 flags = e->state_flags;

    if ((flags & (ENTITY_STATE_POSE_STATIC | ENTITY_STATE_POSE_DIRECT)) != 0) {
        return (JointPose *)body->control;
    }
    if ((flags & ENTITY_STATE_POSE_ANIM) == 0) {
        return 0;
    }
    return ANIM_CTRL_POSES(body->control);
}
