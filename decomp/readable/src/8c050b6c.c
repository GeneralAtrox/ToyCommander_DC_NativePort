#include "game.h"

/* Sets the pose mixer's frame to the body's joint count (or its frame limit when that is lower), then evaluates it. */
void Body_UpdateStaticPose(RigidBody *body)
{
    LibPoseMixer *mixer;
    BodyModel *model;
    u32 frame;
    u32 limit;

    if (body == NULL) {
        return;
    }
    mixer = (LibPoseMixer *)body->control;
    if (mixer == NULL) {
        return;
    }
    model = body->model;
    if (model == NULL) {
        POSE_MIXER_FRAME(mixer) = POSE_MIXER_FRAME_MAX(mixer);
    } else {
        frame = POSE_MIXER_FRAME_MAX(mixer);
        limit = (u32)model->count_18;
        if (frame < limit) {
            POSE_MIXER_FRAME(mixer) = frame;
        } else {
            POSE_MIXER_FRAME(mixer) = limit;
        }
    }
    Lib_PoseMixerEvaluate(mixer);
}
