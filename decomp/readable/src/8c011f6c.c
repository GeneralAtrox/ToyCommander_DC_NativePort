#include "game.h"

static Vec3 MakeVec3(f32 x, f32 y, f32 z)
{
    Vec3 v;

    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

/* Camera of a kind-11 (hovering) unit: the camera frame passed in is moved behind the followed unit, leaning with
 * the body's angular momentum and tilting with its roll node, then attached to the level and set as the view's
 * transform. */
void Camera_UpdateKind11(s32 view, f32 cam_r0x, f32 cam_r0y, f32 cam_r0z, f32 cam_r1x, f32 cam_r1y, f32 cam_r1z, f32 cam_r2x, f32 cam_r2y, f32 cam_r2z, f32 cam_px, f32 cam_py, f32 cam_pz)
{
    Viewport *vp = &g_viewports[view];
    Entity *followed = vp->followed;
    RigidBody *body = followed->body;
    UnitExt *unit = followed->ext.unit;
    Transform cam;
    Vec3 to_cam;
    Vec3 dir;
    Vec3 look_up;
    Mat3 body_frame;
    Mat3 lean_frame;
    Mat3 roll_mat;
    s32 roll;
    s32 roll_target;
    s32 tilt;
    s32 pitch = 0;
    s32 yaw = 0;
    f32 pitch_target;
    f32 yaw_target;
    f32 to_cam_y;
    f32 dist;
    f32 fwd_speed;
    f32 speed;
    f32 along;

    cam.rot.row[0] = MakeVec3(cam_r0x, cam_r0y, cam_r0z);
    cam.rot.row[1] = MakeVec3(cam_r1x, cam_r1y, cam_r1z);
    cam.rot.row[2] = MakeVec3(cam_r2x, cam_r2y, cam_r2z);
    cam.pos = MakeVec3(cam_px, cam_py, cam_pz);

    /* Roll: the roll node's angle, signed; a dead zone of 1024 is taken off it, then it is scaled by 0.8. */
    roll = UNIT_ROLL_NODE(unit)->current;
    if (roll > ANGLE_HALF_TURN) {
        roll -= ANGLE_FULL_TURN;
    }
    if (Math_AbsInt(roll) < 1024) {
        roll_target = 0;
    } else {
        if (roll > 0) {
            roll -= 1024;
        } else {
            roll += 1024;
        }
        roll_target = sh4_ftrc((f32)roll * 0.79999995f);
    }

    /* The tilt eases towards the target, unless it was reset. */
    tilt = roll_target;
    if (vp->cam_tilt != CAM_LAG_RESET) {
        tilt = sh4_ftrc(sh4_fmac(0.79999995f, (f32)vp->cam_tilt, (f32)roll_target * 0.19999999f));
    }
    vp->cam_tilt = tilt;

    dist = sh4_fsqrt_rm(Vec3_DistanceSq(&cam.pos, &body->xform.pos));
    fwd_speed = Vec3_DotXyz(&body->dyn.velocity, body->xform.rot.row[0].z, body->xform.rot.row[1].z, body->xform.rot.row[2].z);
    if (0.0f > fwd_speed) {
        speed = UNIT_K11_THRUST_LOW(unit);
    } else {
        speed = unit->k11_speed;
    }

    /* The offset from the body to the camera, pulled in by the speed along it. to_cam_y keeps the offset's y before
     * it is normalised: Mat3_FromForward is passed it as its pass_fr9 argument. */
    to_cam.x = cam.pos.x - body->xform.pos.x;
    to_cam.y = cam.pos.y - body->xform.pos.y;
    to_cam.z = cam.pos.z - body->xform.pos.z;
    to_cam_y = to_cam.y;
    Vec3_NormalizeOrZero(&to_cam, &to_cam);
    along = Vec3_Dot(&to_cam, &body->dyn.velocity) / speed;
    CamVec_Scale(&to_cam, &to_cam, dist - along * 25.0f);
    Mat3_MulVec3Transposed(&to_cam, &cam.rot, &to_cam, 0.0f, 0.0f, 0.0f, body->xform.pos.y);

    /* Angles of the camera's forward direction in a frame built from the body's up axis. The one vector is used
     * for both (the original reuses its stack slot). */
    CamVec_Set(&dir, body->xform.rot.row[0].y, body->xform.rot.row[1].y, body->xform.rot.row[2].y);
    Mat3_FromForward(&body_frame, &dir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, to_cam_y, 0.0f, sh4_fr(11));
    CamVec_Set(&dir, cam.rot.row[0].z, cam.rot.row[1].z, cam.rot.row[2].z);
    CamAngles_FromDir(&pitch, &yaw, &dir, &body_frame);

    /* Lean: the body's angular momentum drives the pitch and yaw targets, which the lag values ease towards. */
    pitch_target = -Vec3_DotXyz(&body->dyn.ang_momentum, body->xform.rot.row[0].x, body->xform.rot.row[1].x, body->xform.rot.row[2].x) / (BODY_K11_PITCH_SCALE(body) * 1100.0f) * 3000.0f;
    vp->cam_pitch_lag = sh4_ftrc(sh4_fmac(0.9f, (f32)vp->cam_pitch_lag - pitch_target, pitch_target));
    yaw_target = -Vec3_DotXyz(&body->dyn.ang_momentum, body->xform.rot.row[0].y, body->xform.rot.row[1].y, body->xform.rot.row[2].y) / (BODY_K11_YAW_SCALE(body) * 1100.0f) * 3000.0f;
    vp->cam_yaw_lag = sh4_ftrc(sh4_fmac(0.9f, (f32)vp->cam_yaw_lag - yaw_target, yaw_target));

    pitch += vp->cam_pitch_lag;
    yaw += vp->cam_yaw_lag;
    Mat3_FromFrameAngles(&cam.rot, &body_frame, pitch, yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sh4_fr(11));
    pitch += sh4_ftrc((f32)vp->cam_pitch_lag * 0.35f);
    yaw += sh4_ftrc((f32)vp->cam_yaw_lag * 0.35f);
    Mat3_FromFrameAngles(&lean_frame, &body_frame, pitch, yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sh4_fr(11));
    Mat3_MulVec3(&to_cam, &lean_frame, &to_cam);
    CamVec_Add(&cam.pos, &to_cam, &body->xform.pos);

    /* The camera before the roll is what the view keeps; the roll is applied to the transform that is attached. */
    vp->cam_xf = cam;
    Mat3_SetRotZ(&roll_mat, tilt);
    Mat3_Mul(&cam.rot, &cam.rot, &roll_mat);

    if (vp->mount_override == 0 && unit->cam_index == 0) {
        CamVec_Set(&look_up, body->xform.rot.row[0].y, body->xform.rot.row[1].y, body->xform.rot.row[2].y);
        CamVec_AddScaled(&cam.pos, &look_up, -11.0f);
    } else {
        Camera_CollideAndAttach(&cam, view, 1.25f);
    }
    Camera_SetTransform(&cam);
}
