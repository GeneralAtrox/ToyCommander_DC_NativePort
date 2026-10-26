#include "game.h"

/* Camera of a kind-10 unit: aims the viewport camera from the unit's body and its aim tilt, blends toward the
 * unit's cam view when it has one, then sets the camera transform. */
void Camera_UpdateKind10(s32 view, f32 cam_r0x, f32 cam_r0y, f32 cam_r0z, f32 cam_r1x, f32 cam_r1y, f32 cam_r1z, f32 cam_r2x, f32 cam_r2y, f32 cam_r2z, f32 cam_px, f32 cam_py, f32 cam_pz)
{
    Viewport *vp = &g_viewports[view];
    Entity *ent = vp->followed;
    RigidBody *body = ent->body;
    UnitExt *unit = ent->ext.unit;
    Transform cam;
    Mat3 basis;
    Mat3 roll;
    Mat3 up;
    Mat3 tilt_mat;
    Vec3 dir = { 0.0f, 0.0f, 0.0f };
    Vec3 offset;
    Vec3 *eye = &up.row[2];
    s32 yaw_a = 0;
    s32 pitch_a = 0;
    s32 yaw_b = 0;
    s32 pitch_b = 0;
    s32 angle_min = 0;
    s32 angle_max = 0;
    u32 angle_cur = 0u;
    f32 blend = 0.0f;
    f32 track_speed;
    f32 forward_speed;
    f32 dist;
    f32 along;
    f32 ratio;
    f32 lead;
    f32 offset_scale;
    f32 offset_dy;
    f32 yaw_spin;
    f32 accel_limit;
    f32 turn;
    f32 lag;
    f32 smoothed;
    f32 range;
    f32 scale;
    f32 aim_depth;
    f32 neg_depth;
    f32 aim_fwd;
    f32 aim_up;
    f32 slope;
    f32 slope_angle;
    s32 tilt;
    s32 limit;
    s32 target;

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

    Mat3_FromForward(&basis, &ent->ext.base->accel_dir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    /* Distance from the camera to the body, and the track speed for the body's direction of travel. */
    dist = sh4_fsqrt_rm(Vec3_DistanceSq(&cam.pos, &body->xform.pos));
    forward_speed = Vec3_DotXyz(&body->dyn.velocity, body->xform.rot.row[0].z, body->xform.rot.row[1].z,
                                body->xform.rot.row[2].z);
    if (0.0f > forward_speed) {
        track_speed = unit->k10_speed_back;
    } else {
        track_speed = unit->k10_speed_fwd;
    }

    /* Offset from the body to the camera, pulled in by the body's lead. */
    offset.x = cam.pos.x - body->xform.pos.x;
    offset.y = cam.pos.y - body->xform.pos.y;
    offset.z = cam.pos.z - body->xform.pos.z;
    offset_dy = offset.y;
    Vec3_Normalize(&offset, &offset);
    along = Vec3_Dot(&offset, &body->dyn.velocity);
    ratio = along / track_speed;
    lead = ratio * 25.0f;
    offset_scale = dist - lead;
    offset.x = offset.x * offset_scale;
    offset.y = offset.y * offset_scale;
    offset.z = offset.z * offset_scale;
    Mat3_MulVec3Transposed(&offset, &cam.rot, &offset, 0.0f, 0.0f, 0.0f, offset_scale);

    /* Up frame from the body's y axis; yaw and pitch of the body's and the viewport's forward axes in it. */
    dir.x = body->xform.rot.row[0].y;
    dir.y = body->xform.rot.row[1].y;
    dir.z = body->xform.rot.row[2].y;
    Mat3_FromForward(&up, &dir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, offset_dy, 0.0f, 0.0f);
    dir.x = cam.rot.row[0].z;
    dir.y = cam.rot.row[1].z;
    dir.z = cam.rot.row[2].z;
    CamAngles_FromDir(&pitch_a, &yaw_a, &dir, &up);
    dir.x = vp->cam_xf.rot.row[0].z;
    dir.y = vp->cam_xf.rot.row[1].z;
    dir.z = vp->cam_xf.rot.row[2].z;
    CamAngles_FromDir(&pitch_b, &yaw_b, &dir, &up);
    CamAngles_Lerp(&pitch_a, &yaw_b, pitch_a, yaw_a, pitch_b, yaw_b, 0.9f);

    /* Yaw turn from the body's spin, smoothed into the viewport's yaw lag. */
    yaw_spin = Vec3_DotXyz(&body->dyn.ang_momentum, body->xform.rot.row[0].y, body->xform.rot.row[1].y,
                           body->xform.rot.row[2].y);
    if (BODY_FWD_ACCEL(body) == 0.0f) {
        accel_limit = 550.0f;
    } else {
        accel_limit = 825.0f;
    }
    turn = -yaw_spin / (BODY_SPIN_RADIUS(body) * accel_limit);
    turn = turn * 3000.0f;
    lag = (f32)vp->cam_yaw_lag - turn;
    smoothed = sh4_fmac(0.9f, lag, turn);
    vp->cam_yaw_lag = sh4_ftrc(smoothed);
    yaw_a = yaw_a + vp->cam_yaw_lag;
    Mat3_FromFrameAngles(&cam.rot, &up, pitch_a, yaw_a, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    /* Camera rotation from the basis, then the roll frame from the lagged yaw. */
    dir.x = cam.rot.row[0].z;
    dir.y = cam.rot.row[1].z;
    dir.z = cam.rot.row[2].z;
    CamAngles_FromDir(&pitch_a, &yaw_a, &dir, &basis);
    Mat3_FromFrameAngles(&cam.rot, &basis, pitch_a, yaw_a, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    yaw_a = yaw_a + sh4_ftrc((f32)vp->cam_yaw_lag * 0.14999999f);
    Mat3_FromFrameAngles(&roll, &basis, pitch_a, yaw_a, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Mat3_MulVec3(&offset, &roll, &offset);
    cam.pos.x = offset.x + body->xform.pos.x;
    cam.pos.y = offset.y + body->xform.pos.y;
    cam.pos.z = offset.z + body->xform.pos.z;
    vp->cam_xf = cam;

    if (unit->cam_mode > 1) {
        vp->cam_tilt = CAM_LAG_RESET;
    } else if (Entity_HasCamView(ent) != 0) {
        if (unit->weapon == 1 && Entity_GetCamView(ent, &angle_min, &angle_max, &angle_cur) != 0
            && unit->cam_index != 0) {
            /* Blend toward the cam view: how far the current angle lies between its limits. */
            if ((s32)angle_cur > 0x8000) {
                angle_cur = angle_cur - 0x10000u;
            }
            blend = (f32)(s32)(angle_cur - (u32)angle_min) / (f32)(s32)(angle_max - (u32)angle_min);
            blend = (blend - 0.5f) * 2.0f;
            if (0.0f > blend) {
                blend = 0.0f;
            }
            if (blend > 1.0f) {
                blend = 1.0f;
            }
            blend = blend * 0.95f;

            /* The eye: the body's translation when the model has one, else the body position. */
            if (body->model != NULL) {
                if ((body->node_flags & 1u) == 0u) {
                    *eye = body->xform.pos;
                } else {
                    Xmtrx_LoadTransform(&body->xform);
                    Xmtrx_TranslateNeg(&body->model->offset);
                    Xmtrx_StoreTranslation(eye);
                }
            }
            eye->x = eye->x - cam.pos.x;
            eye->y = eye->y - cam.pos.y;
            eye->z = eye->z - cam.pos.z;
            offset.x = body->xform.rot.row[0].y;
            offset.y = body->xform.rot.row[1].y;
            offset.z = body->xform.rot.row[2].y;
            scale = Vec3_Dot(&offset, eye) * blend;
            cam.pos.x = sh4_fmac(scale, offset.x, cam.pos.x);
            cam.pos.y = sh4_fmac(scale, offset.y, cam.pos.y);
            cam.pos.z = sh4_fmac(scale, offset.z, cam.pos.z);
        }

        /* Offset from the camera to the aim point, turned into the tilt angle. */
        range = sh4_fsqrt_rm(g_weaponRangeSq[unit->slots[1].level]);
        offset.x = vp->aim_point.x - cam.pos.x;
        offset.y = vp->aim_point.y - cam.pos.y;
        offset.z = vp->aim_point.z - cam.pos.z;
        eye->x = cam.rot.row[0].x;
        eye->y = cam.rot.row[1].x;
        eye->z = cam.rot.row[2].x;
        aim_depth = Vec3_Dot(&offset, eye);
        neg_depth = -aim_depth;
        offset.x = sh4_fmac(neg_depth, eye->x, offset.x);
        offset.y = sh4_fmac(neg_depth, eye->y, offset.y);
        offset.z = sh4_fmac(neg_depth, eye->z, offset.z);
        Vec3_Normalize(&offset, &offset);
        aim_fwd = Vec3_DotXyz(&offset, cam.rot.row[0].z, cam.rot.row[1].z, cam.rot.row[2].z);
        tilt = sh4_ftrc(Math_Acos(aim_fwd) * 10430.378f);
        if (tilt > 0x8000) {
            tilt = tilt - 0x10000;
        }
        if (unit->weapon == 3) {
            tilt = 0;
        }
        aim_up = Vec3_DotXyz(&offset, cam.rot.row[0].y, cam.rot.row[1].y, cam.rot.row[2].y);
        if (0.0f > aim_up) {
            tilt = -tilt;
        }

        /* Limit of the tilt from the viewport's screen geometry. */
        slope = g_frustumSlopeY - ((vp->hud_rect[1] - (f32)vp->screen_y) + range) / (f32)vp->screen_h;
        slope_angle = Math_Atan2(slope, 1.0f);
        limit = sh4_ftrc(slope_angle * 10430.378f);
        if (Math_AbsInt(tilt) > limit) {
            if (tilt < -4096 && unit->weapon == 2) {
                tilt = -4096;
            }
            if (tilt < 0) {
                limit = -limit;
            }
            target = limit - tilt;
            if (vp->cam_tilt == CAM_LAG_RESET) {
                vp->cam_tilt = target;
            } else {
                vp->cam_tilt = sh4_ftrc(sh4_fmac(0.25f, (f32)(target - vp->cam_tilt), (f32)vp->cam_tilt));
            }
        } else {
            if (vp->cam_tilt == CAM_LAG_RESET) {
                vp->cam_tilt = 0;
            } else {
                vp->cam_tilt = sh4_ftrc((f32)vp->cam_tilt * 0.75f);
            }
        }
        Mat3_SetRotX(&tilt_mat, vp->cam_tilt);
        Mat3_Mul(&cam.rot, &cam.rot, &tilt_mat);
    }

    if (vp->mount_override != 0 || unit->cam_index != 0) {
        Camera_CollideAndAttach(&cam, view, 1.5f);
    }
    Camera_SetTransform(&cam);
}
