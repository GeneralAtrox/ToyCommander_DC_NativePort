#include "game.h"

/* Turns every aim joint of an entity towards its target. */
void Entity_UpdateAimJoints(Entity *ent)
{
    s32 count;
    AimJoint **joints;
    s32 i;

    /* Entity does not declare the joint count (0x88) or the joint array (0x8c) yet. */
    count = *(s32 *)((u8 *)ent + 0x88);
    if (count <= 0) {
        return;
    }
    joints = *(AimJoint ***)((u8 *)ent + 0x8c);
    for (i = 0; i < count; i++) {
        Aim_UpdateJoint(ent, joints[i], 0.0f, 0.0f, 0.0f, 0.0f);
    }
}
