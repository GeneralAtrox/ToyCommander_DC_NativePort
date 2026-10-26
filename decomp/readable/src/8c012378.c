#include "game.h"

/* Aims the default camera of a viewport from the entity it follows: the camera is pulled back by the unit's
 * speed along its heading, turned by the smoothed spin of the body, then collided with the scene. */
void Camera_UpdateDefault(s32 view, f32 cam_r0x, f32 cam_r0y, f32 cam_r0z, f32 cam_r1x, f32 cam_r1y, f32 cam_r1z, f32 cam_r2x, f32 cam_r2y, f32 cam_r2z, f32 cam_px, f32 cam_py, f32 cam_pz)
{
    Viewport *vp;
    Entity *followed;
    RigidBody *body;
    UnitExt *unit;
    Transform cam;
    /* One vector is reused for the body axis, then the offset to the camera, as the original reuses its slot. */
    Vec3 offset = {0};
    Vec3 dir = {0};
    Vec3 fwd_scaled = {0};
    Mat3 frame = {0};
    Mat3 aim = {0};
    s32 pitch = 0;
    s32 yaw = 0;
    f32 along_fwd;
    f32 vel_fwd;
    f32 speed;
    f32 dist;
    f32 lead;
    f32 back_dist;
    f32 spin;
    f32 scale;
    f32 steer;
    f32 smoothed;

    vp = &g_viewports[view];
    followed = vp->followed;
    body = followed->body;
    unit = followed->ext.unit;

    cam.rot.row[0].x = cam_r0x;
    cam.rot.row[0].y = cam_r0y;
    cam.rot.row[0].z = cam_r0z;
    cam.rot.row[1].x = cam_r1x;
    cam.rot.row[1].y = cam_r1y;
    cam.rot.row[1].z = cam_r1z;
    cam.rot.row[2].x = cam_r2x;
    cam.rot.row[2].y = cam_r2y;
    cam.rot.row[2].z = cam_r2z;
    cam.pos.x = cam_px;
    cam.pos.y = cam_py;
    cam.pos.z = cam_pz;

    CamVec_Set(&offset, body->xform.rot.row[0].z, body->xform.rot.row[1].z, body->xform.rot.row[2].z);
    along_fwd = Vec3_Dot(&body->dyn.velocity, &offset);
    CamVec_Scale(&fwd_scaled, &offset, along_fwd);

    dist = CamVec_Distance(&cam.pos, &body->xform.pos);

    vel_fwd = Vec3_DotXyz(&body->dyn.velocity, body->xform.rot.row[0].z, body->xform.rot.row[1].z, body->xform.rot.row[2].z);
    if (0.0f > vel_fwd) {
        speed = unit->k12_speed_back;
    } else {
        speed = unit->k12_speed_fwd;
    }

    CamVec_Sub(&offset, &cam.pos, &body->xform.pos);
    Vec3_Normalize(&offset, &offset);
    lead = Vec3_Dot(&offset, &fwd_scaled) / speed;
    back_dist = dist - lead * 25.0f;
    CamVec_Scale(&offset, &offset, back_dist);
    Mat3_MulVec3Transposed(&offset, &cam.rot, &offset, 0.0f, 0.0f, 0.0f, 0.0f);

    CamVec_Set(&dir, body->xform.rot.row[0].y, body->xform.rot.row[1].y, body->xform.rot.row[2].y);
    Mat3_FromForward(&frame, &dir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    CamVec_Set(&dir, cam.rot.row[0].z, cam.rot.row[1].z, cam.rot.row[2].z);
    CamAngles_FromDir(&pitch, &yaw, &dir, &frame);

    spin = Vec3_DotXyz(&body->dyn.ang_momentum, body->xform.rot.row[0].y, body->xform.rot.row[1].y, body->xform.rot.row[2].y);
    /* Body word 0x120 is an unnamed kind-10 float (not declared in s29/s03). */
    if (BODY_FWD_ACCEL(body) == 0.0f) {
        scale = 733.32587f;
    } else {
        scale = 1100.0f;
    }
    steer = (-spin / (*(f32 *)((u8 *)body + 0x120) * scale)) * 3000.0f;

    smoothed = sh4_fmac(0.9f, (f32)vp->cam_yaw_lag - steer, steer);
    vp->cam_yaw_lag = sh4_ftrc(smoothed);
    yaw = yaw + vp->cam_yaw_lag;

    Mat3_FromFrameAngles(&cam.rot, &frame, pitch, yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    yaw = yaw + sh4_ftrc((f32)vp->cam_yaw_lag * 0.14999999f);
    Mat3_FromFrameAngles(&aim, &frame, pitch, yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Mat3_MulVec3(&offset, &aim, &offset);
    CamVec_Add(&cam.pos, &offset, &body->xform.pos);

    vp->cam_xf = cam;

    if (vp->mount_override == 0 && unit->cam_index == 0) {
        cam.pos.y = cam.pos.y - 5.0f;
    } else {
        Camera_CollideAndAttach(&cam, view, 1.25f);
    }
    Camera_SetTransform(&cam);
}
