#include "game.h"

/* Starts a body's static pose from the unit's animation; a unit with no static pose animation gets the plain poses. */
void Entity_InitBodyPose(Entity *e)
{
    RigidBody *body = e->body;
    s32 anim_id = Unit_GetStaticPoseAnim(e);

    if (anim_id > 0) {
        LibPoseMixer *mixer;
        void *motion;

        e->state_flags |= ENTITY_STATE_POSE_STATIC;
        mixer = (LibPoseMixer *)World_Alloc(LIB_POSE_MIXER_SIZE);
        motion = World_GetAnim(anim_id);
        Body_SetStaticPose(body, mixer, motion);
    } else {
        Entity_InitPoses(e);
    }
}
