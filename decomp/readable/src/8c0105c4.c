#include "game.h"

/* Gives an entity its joint pose array, unless it plays an animation: then its animation controller is set up. */
void Entity_InitPoses(Entity *e)
{
    EntityExtBase *ext = e->ext.base;
    RigidBody *body = e->body;
    void *poses;

    if (ENTITY_EXT_ANIMATED(ext) != 0 && e->desc->kind != ENTITY_KIND_UNIT_K10 && ext->anim_current > 0) {
        Entity_InitAnimCtrl(e);
        return;
    }

    e->state_flags |= ENTITY_STATE_POSE_DIRECT;
    ext->anim_result = 0;

    /* Pose 0 is the whole model, then one pose per joint. */
    poses = World_Alloc(sizeof(JointPose) * (ENTITY_POSE_COUNT + 1));
    JointPoses_Reset(ENTITY_POSE_COUNT, poses);
    body->control = poses;
}
