#include "game.h"

/* Moves an entity one step along its spline track: places its body on the curve, sets its rotation from the
 * path, and for a body with physics also sets its velocity along the path and clears its spin. */
void Spline_MoveEntity(Entity *ent, SplineTrack *track, f32 unused_fr4, f32 pass_fr5)
{
    RigidBody *body;
    Spline *spline;
    Mat3 path_rot;
    Vec3 axis = { 0.0f, 0.0f, 0.0f };
    Mat3 twist;
    f32 segment_t;
    f32 turn_angle;
    s32 kind;
    s32 angle;
    u32 flags;
    s32 offset_was_set;

    (void)unused_fr4;

    spline = &track->spline;
    if (spline->step > spline->length) {
        return;
    }

    body = ent->body;
    kind = ent->desc->kind;

    /* The mesh offset is added to the position below, so it is taken out before the curve sets the position. */
    offset_was_set = 0;
    if (kind >= 5 && (body->node_flags & MESH_NODE_POS_SET) != 0) {
        offset_was_set = 1;
        body->node_flags &= ~MESH_NODE_POS_SET;
    }

    /* The original never writes fr5 before this call, so the caller's value reaches Spline_Advance there. */
    sh4_set_fr(5, pass_fr5);
    Spline_Advance(&body->xform.pos, &path_rot, spline);

    if (offset_was_set && body->model != NULL && (body->node_flags & MESH_NODE_POS_SET) == 0) {
        Mat3_MulVec3(&axis, &body->xform.rot, &MESH_OFFSET(body->model));
        body->xform.pos.x += axis.x;
        body->xform.pos.y += axis.y;
        body->xform.pos.z += axis.z;
        body->node_flags |= MESH_NODE_POS_SET;
    }

    segment_t = spline->step / spline->length;
    flags = track->head.flags;

    if ((flags & TRACK_FLAG_2) != 0) {
        Mat3_Slerp(&body->xform.rot, &spline->keys[1].rot, &spline->keys[2].rot, segment_t);
    } else if ((flags & TRACK_START_FLAG_8) != 0) {
        /* The rotation's z column is the axis; the turn angle is in 1/65536 turns (10430.378 = 65536 / 2pi). */
        axis.x = path_rot.row[0].z;
        axis.y = path_rot.row[1].z;
        axis.z = path_rot.row[2].z;
        turn_angle = sh4_fmac(spline->turn_next - spline->turn_prev, segment_t, spline->turn_prev * 10430.378f);
        angle = sh4_ftrc(turn_angle);
        Mat3_FromAxisAngle(&twist, &axis, angle, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        Mat3_Mul(&body->xform.rot, &twist, &path_rot);
    } else if ((flags & TRACK_START_FLAG_10) == 0) {
        Mat3_Transpose(&body->xform.rot, &path_rot);
    }

    if (kind >= ENTITY_KIND_FIRST_BODY) {
        VecAcc_LoadColumn2(&body->xform.rot);
        VecAcc_Scale(spline->speed);
        VecAcc_Store(&body->dyn.velocity);
        body->dyn.ang_velocity.x = 0.0f;
        body->dyn.ang_velocity.y = 0.0f;
        body->dyn.ang_velocity.z = 0.0f;
    }
}
