#include "game.h"

static Vec3 MakeVec3(f32 x, f32 y, f32 z)
{
    Vec3 v;

    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

/* Follow camera of a kind-10 (tracked) unit: places the camera behind the unit with a lag that depends on its
 * speed, leans it into turns, optionally blends towards a mounted camera view and tilts it so the weapon's aim
 * point stays on screen. */
void Camera_UpdateKind10(s32 view, f32 cam_r0x, f32 cam_r0y, f32 cam_r0z, f32 cam_r1x, f32 cam_r1y, f32 cam_r1z, f32 cam_r2x, f32 cam_r2y, f32 cam_r2z, f32 cam_px, f32 cam_py, f32 cam_pz)
{
    Viewport *vp = &g_viewports[view];
    Entity *unit = vp->followed;
    RigidBody *body = unit->body;
    UnitExt *ext = unit->ext.unit;
    RigidBody *track_body;
    Transform cam;
    Mat3 accel_frame;
    Mat3 up_frame = {0};
    Mat3 offset_rot;
    Mat3 tilt_rot;
    Vec3 offset;
    Vec3 dir;
    Vec3 eye = {0};
    Vec3 side;
    s32 pitch = 0;
    s32 yaw = 0;
    s32 prev_pitch = 0;
    s32 prev_yaw = 0;
    s32 view_min = 0;
    s32 view_cur = 0;
    u32 view_max = 0;
    f32 dist;
    f32 fwd;
    f32 speed;
    f32 ratio;
    f32 back;
    f32 turn;
    f32 turn_scale;
    f32 lean;
    f32 blend;
    f32 along;
    f32 range;
    f32 cos_angle;
    f32 slope;
    s32 aim_pitch;
    s32 limit;

    cam.rot.row[0] = MakeVec3(cam_r0x, cam_r0y, cam_r0z);
    cam.rot.row[1] = MakeVec3(cam_r1x, cam_r1y, cam_r1z);
    cam.rot.row[2] = MakeVec3(cam_r2x, cam_r2y, cam_r2z);
    cam.pos = MakeVec3(cam_px, cam_py, cam_pz);

    Mat3_FromForward(&accel_frame, &unit->ext.base->accel_dir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    dist = sh4_fsqrt_rm(Vec3_DistanceSq(&cam.pos, &body->xform.pos));
    fwd = Vec3_DotXyz(&body->dyn.velocity, body->xform.rot.row[0].z, body->xform.rot.row[1].z,
                      body->xform.rot.row[2].z);
    if (0.0f > fwd) {
        speed = ext->k10_speed_back;
    } else {
        speed = ext->k10_speed_fwd;
    }

    /* Direction from the unit to the camera, pulled in by the speed along it. */
    offset.x = cam.pos.x - body->xform.pos.x;
    offset.y = cam.pos.y - body->xform.pos.y;
    offset.z = cam.pos.z - body->xform.pos.z;
    Vec3_Normalize(&offset, &offset);
    ratio = Vec3_Dot(&offset, &body->dyn.velocity) / speed;
    back = dist - ratio * 25.0f;
    offset.z = offset.z * back;
    offset.x = offset.x * back;
    offset.y = offset.y * back;
    Mat3_MulVec3Transposed(&offset, &cam.rot, &offset, 0.0f, 0.0f, 0.0f, back);

    track_body = unit->body;
    dir.x = body->xform.rot.row[0].y;
    dir.y = body->xform.rot.row[1].y;
    dir.z = body->xform.rot.row[2].y;
    Mat3_FromForward(&up_frame, &dir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, cam.pos.y - body->xform.pos.y, 0.0f, 0.0f);

    dir.x = cam.rot.row[0].z;
    dir.y = cam.rot.row[1].z;
    dir.z = cam.rot.row[2].z;
    CamAngles_FromDir(&pitch, &yaw, &dir, &up_frame);

    dir.x = vp->cam_xf.rot.row[0].z;
    dir.y = vp->cam_xf.rot.row[1].z;
    dir.z = vp->cam_xf.rot.row[2].z;
    CamAngles_FromDir(&prev_pitch, &prev_yaw, &dir, &up_frame);

    /* The yaw result goes to prev_yaw, which is not read again (as in the original). */
    CamAngles_Lerp(&pitch, &prev_yaw, pitch, yaw, prev_pitch, prev_yaw, 0.9f);

    /* Lean into turns. */
    turn = Vec3_DotXyz(&body->dyn.ang_momentum, body->xform.rot.row[0].y, body->xform.rot.row[1].y,
                       body->xform.rot.row[2].y);
    if (*(f32 *)((u8 *)track_body + 0x138) == 0.0f) {
        turn_scale = 550.0f;
    } else {
        turn_scale = 825.0f;
    }
    lean = -turn / (*(f32 *)((u8 *)track_body + 0x124) * turn_scale);
    lean = lean * 3000.0f;
    vp->cam_yaw_lag = sh4_ftrc(0.9f * ((f32)(s32)vp->cam_yaw_lag - lean) + lean);
    yaw += (s32)vp->cam_yaw_lag;
    Mat3_FromFrameAngles(&cam.rot, &up_frame, pitch, yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    dir.x = cam.rot.row[0].z;
    dir.y = cam.rot.row[1].z;
    dir.z = cam.rot.row[2].z;
    CamAngles_FromDir(&pitch, &yaw, &dir, &accel_frame);
    Mat3_FromFrameAngles(&cam.rot, &accel_frame, pitch, yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    yaw += sh4_ftrc((f32)(s32)vp->cam_yaw_lag * 0.14999999f);
    Mat3_FromFrameAngles(&offset_rot, &accel_frame, pitch, yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Mat3_MulVec3(&offset, &offset_rot, &offset);

    cam.pos.x = offset.x + body->xform.pos.x;
    cam.pos.y = offset.y + body->xform.pos.y;
    cam.pos.z = offset.z + body->xform.pos.z;
    vp->cam_xf = cam;

    if (ext->cam_mode > 1) {
        vp->cam_tilt = CAM_LAG_RESET;
    } else if (Entity_HasCamView(unit)) {
        if (ext->weapon == 1 && Entity_GetCamView(unit, &view_min, &view_cur, &view_max) && ext->cam_index != 0) {
            /* Blend the camera towards the unit's eye line by the mounted view's position. */
            if (view_cur > 0x8000) {
                view_cur -= 0x10000;
            }
            blend = (f32)(view_cur - view_min) / (f32)((s32)view_max - view_min);
            blend = blend + -0.5f;
            blend = blend * 2.0f;
            if (0.0f > blend) {
                blend = 0.0f;
            }
            if (blend > 1.0f) {
                blend = 1.0f;
            }
            blend = blend * 0.95f;

            if (body->model != NULL) {
                if (body->node_flags & 1u) {
                    Xmtrx_LoadTransform(&body->xform);
                    Xmtrx_TranslateNeg(&body->model->offset);
                    Xmtrx_StoreTranslation(&eye);
                } else {
                    eye = body->xform.pos;
                }
            }
            eye.x = eye.x - cam.pos.x;
            eye.y = eye.y - cam.pos.y;
            eye.z = eye.z - cam.pos.z;
            dir.z = body->xform.rot.row[2].y;
            dir.y = body->xform.rot.row[1].y;
            dir.x = body->xform.rot.row[0].y;
            along = Vec3_Dot(&dir, &eye) * blend;
            cam.pos.y = along * dir.y + cam.pos.y;
            cam.pos.z = along * dir.z + cam.pos.z;
            cam.pos.x = along * dir.x + cam.pos.x;
        }

        /* Tilt the camera so the aim point is inside the view. */
        range = sh4_fsqrt_rm(g_weaponRangeSq[ext->slots[1].level]);
        dir.x = vp->aim_point.x - cam.pos.x;
        dir.y = vp->aim_point.y - cam.pos.y;
        dir.z = vp->aim_point.z - cam.pos.z;
        side.z = cam.rot.row[2].x;
        side.y = cam.rot.row[1].x;
        side.x = cam.rot.row[0].x;
        along = -Vec3_Dot(&dir, &side);
        dir.z = along * side.z + dir.z;
        dir.y = along * side.y + dir.y;
        dir.x = along * side.x + dir.x;
        Vec3_Normalize(&dir, &dir);

        cos_angle = Vec3_DotXyz(&dir, cam.rot.row[0].z, cam.rot.row[1].z, cam.rot.row[2].z);
        aim_pitch = sh4_ftrc(Math_Acos(cos_angle) * 10430.378f);
        if (aim_pitch > 0x8000) {
            aim_pitch -= 0x10000;
        }
        if (ext->weapon == 3) {
            aim_pitch = 0;
        }
        if (0.0f > Vec3_DotXyz(&dir, cam.rot.row[0].y, cam.rot.row[1].y, cam.rot.row[2].y)) {
            aim_pitch = -aim_pitch;
        }

        slope = vp->hud_rect[1] - (f32)vp->screen_y;
        slope = slope + range;
        slope = slope / (f32)vp->screen_h;
        limit = sh4_ftrc(Math_Atan2(g_frustumSlopeY - slope, 1.0f) * 10430.378f);
        limit = sh4_ftrc((f32)limit * 1.0f);

        if (Math_AbsInt(aim_pitch) > limit) {
            if (aim_pitch < -0x1000 && ext->weapon == 2) {
                aim_pitch = -0x1000;
            }
            if (aim_pitch < 0) {
                limit = -limit;
            }
            if (vp->cam_tilt == CAM_LAG_RESET) {
                vp->cam_tilt = limit - aim_pitch;
            } else {
                s32 tilt = vp->cam_tilt;
                vp->cam_tilt = sh4_ftrc(0.25f * (f32)(limit - aim_pitch - tilt) + (f32)tilt);
            }
        } else if (vp->cam_tilt == CAM_LAG_RESET) {
            vp->cam_tilt = 0;
        } else {
            vp->cam_tilt = sh4_ftrc((f32)vp->cam_tilt * 0.75f);
        }
        Mat3_SetRotX(&tilt_rot, vp->cam_tilt);
        Mat3_Mul(&cam.rot, &cam.rot, &tilt_rot);
    }

    if (vp->mount_override != 0 || ext->cam_index != 0) {
        Camera_CollideAndAttach(&cam, view, 1.5f);
    }
    Camera_SetTransform(&cam);
}
