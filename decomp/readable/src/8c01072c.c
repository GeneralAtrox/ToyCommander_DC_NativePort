#include "game.h"

/* Steps the pose animation of an entity: advances its current animation, adds the horizontal root motion to the
 * motion distance, and starts the queued animation when the current one has ended. An entity with a static pose
 * (and no animation) only gets its body's pose refreshed. */
void Entity_UpdateAnim(Entity *e)
{
    RigidBody *body;
    EntityExtBase *ext;
    EntityMotion *motion;
    Vec3 root;
    f32 len_sq;
    u32 result;

    body = e->body;
    if ((e->state_flags & ENTITY_STATE_POSE_ANIM) == 0u) {
        if ((e->state_flags & ENTITY_STATE_POSE_STATIC) != 0u) {
            Body_UpdateStaticPose(body);
        }
        return;
    }

    ext = e->ext.base;
    motion = ENTITY_MOTION(e);
    result = Entity_AdvanceAnim(e, g_gameTime);
    ENTITY_EXT_ANIM_RESULT(ext) = result;
    if (ENTITY_EXT_ANIM_CURRENT(ext) > 0) {
        e->event_flags |= ENTITY_EVENT_ANIMATING;
    }

    if ((motion->flags & (ENTITY_MOTION_ON | ENTITY_MOTION_FLAG_4)) == (ENTITY_MOTION_ON | ENTITY_MOTION_FLAG_4)) {
        e->event_flags |= ENTITY_EVENT_DRIVEN;
        root = *ANIM_ROOT_MOTION(body->control);
        if (root.x != 0.0f || root.y != 0.0f || root.z != 0.0f) {
            /* Only the horizontal part of the root motion counts. */
            root.y = 0.0f;
            len_sq = Vec3_LengthSq(&root);
            /* EntityMotion word 0x2c has no field yet: the distance the root motion has covered. */
            *(f32 *)((u8 *)motion + 0x2c) += sh4_fsqrt_rm(len_sq);
        }
    }

    if (ENTITY_EXT_ANIM_QUEUED(ext) > 0 && (ENTITY_EXT_ANIM_RESULT(ext) & ANIM_RESULT_ENDED) != 0u) {
        if (ENTITY_EXT_ANIM_CURRENT(ext) == 0) {
            ENTITY_EXT_ANIM_CURRENT(ext) = ENTITY_EXT_ANIM_QUEUED(ext);
        }
        ENTITY_EXT_ANIM_QUEUED(ext) = 0;
        Entity_StartAnim(e, ENTITY_EXT_ANIM_CURRENT(ext));
    }
}
