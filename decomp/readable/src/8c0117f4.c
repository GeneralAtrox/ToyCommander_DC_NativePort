#include "game.h"

/* Column col of m as a vector: m->row[0][col], m->row[1][col], m->row[2][col]. */
static Vec3 column_of(const Mat3 *m, s32 col)
{
    Vec3 column;

    column.x = ((const f32 *)&m->row[0])[col];
    column.y = ((const f32 *)&m->row[1])[col];
    column.z = ((const f32 *)&m->row[2])[col];
    return column;
}

/* Camera_UpdateKind10: the camera of a viewport that follows a kind-10 unit. It sits behind the unit (offset
 * along the unit's velocity), turns with the unit's yaw and tilt, and is handed to the camera system. */
void Camera_UpdateKind10(s32 view, f32 cam_r0x, f32 cam_r0y, f32 cam_r0z, f32 cam_r1x, f32 cam_r1y, f32 cam_r1z, f32 cam_r2x, f32 cam_r2y, f32 cam_r2z, f32 cam_px, f32 cam_py, f32 cam_pz)
{
    (void)cam_r0x;
    (void)cam_r0y;
    (void)cam_r0z;
    (void)cam_r1x;
    (void)cam_r1y;
    (void)cam_r1z;
    (void)cam_r2x;
    (void)cam_r2y;
    (void)cam_r2z;
    (void)cam_px;
    (void)cam_py;
    (void)cam_pz;
    Viewport *vp = &g_viewports[view];
    Entity *ent = vp->followed;
    RigidBody *body = ent->body;
    UnitExt *unit = ENTITY_UNIT(ent);
    Transform cam = {0};
    Mat3 accel_frame = {0};
    Mat3 up_frame = {0};
    Mat3 aim_rot = {0};
    Mat3 tilt = {0};
    Vec3 body_up = {0};
    Vec3 axis = {0};
    Vec3 offset = {0};
    Vec3 *focus = &up_frame.row[2];
    f32 dist = 0.0f;
    f32 fwd_speed = 0.0f;
    f32 speed = 0.0f;
    f32 slide = 0.0f;
    f32 offset_scale = 0.0f;
    f32 pass_fr9 = 0.0f;
    f32 spin = 0.0f;
    f32 yaw_slip = 0.0f;
    f32 view_frac = 0.0f;
    f32 range = 0.0f;
    f32 dot = 0.0f;
    f32 dot_z = 0.0f;
    f32 dot_y = 0.0f;
    f32 frac = 0.0f;
    f32 atan_angle = 0.0f;
    s32 cam_pitch = 0;
    s32 cam_yaw = 0;
    s32 yaw_before_dir = 0;
    s32 look_pitch = 0;
    s32 look_yaw = 0;
    s32 view_lo = 0;
    s32 view_hi = 0;
    u32 view_angle = 0;
    s32 angle = 0;
    s32 limit = 0;

    Mat3_FromForward(&accel_frame, &ent->ext.base->accel_dir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    dist = sh4_fsqrt_rm(Vec3_DistanceSq(&cam.pos, &body->xform.pos));
    fwd_speed = Vec3_DotXyz(&body->dyn.velocity, body->xform.rot.row[0].z, body->xform.rot.row[1].z,
                            body->xform.rot.row[2].z);
    if (0.0f > fwd_speed) {
        speed = unit->k10_speed_back;
    } else {
        speed = unit->k10_speed_fwd;
    }

    /* Offset from the body to the camera, normalised, then stretched by the distance left after the slide. */
    offset.x = cam.pos.x - body->xform.pos.x;
    offset.y = cam.pos.y - body->xform.pos.y;
    offset.z = cam.pos.z - body->xform.pos.z;
    pass_fr9 = offset.y;
    Vec3_Normalize(&offset, &offset);
    slide = Vec3_Dot(&offset, &body->dyn.velocity) / speed;
    offset_scale = dist - slide * 25.0f;
    offset.x = offset.x * offset_scale;
    offset.y = offset.y * offset_scale;
    offset.z = offset.z * offset_scale;
    Mat3_MulVec3Transposed(&offset, &cam.rot, &offset, 0.0f, 0.0f, 0.0f, offset_scale);

    body_up = column_of(&body->xform.rot, 1);
    axis = body_up;
    Mat3_FromForward(&up_frame, &axis, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, pass_fr9, 0.0f, 0.0f);

    axis = column_of(&cam.rot, 2);
    CamAngles_FromDir(&cam_pitch, &cam_yaw, &axis, &up_frame);
    axis = column_of(&vp->cam_xf.rot, 2);
    CamAngles_FromDir(&look_pitch, &look_yaw, &axis, &up_frame);
    CamAngles_Lerp(&cam_pitch, &look_yaw, cam_pitch, cam_yaw, look_pitch, look_yaw, 0.9f);

    /* Yaw lag: how far the body is turning, scaled by its forward acceleration. */
    spin = Vec3_DotXyz(&body->dyn.ang_momentum, body_up.x, body_up.y, body_up.z);
    yaw_slip = -spin / (BODY_SPIN_RADIUS(body) * (BODY_FWD_ACCEL(body) == 0.0f ? 550.0f : 825.0f));
    yaw_slip = yaw_slip * 3000.0f;
    vp->cam_yaw_lag = sh4_ftrc(0.9f * ((f32)vp->cam_yaw_lag - yaw_slip) + yaw_slip);
    cam_yaw = cam_yaw + vp->cam_yaw_lag;

    Mat3_FromFrameAngles(&cam.rot, &up_frame, cam_pitch, cam_yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    axis = column_of(&cam.rot, 2);
    /* raw.c keeps the yaw it stored before this call (the callee's yaw output does not replace it). */
    yaw_before_dir = cam_yaw;
    CamAngles_FromDir(&cam_pitch, &cam_yaw, &axis, &accel_frame);
    cam_yaw = yaw_before_dir;
    Mat3_FromFrameAngles(&cam.rot, &accel_frame, cam_pitch, cam_yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    cam_yaw = cam_yaw + sh4_ftrc((f32)vp->cam_yaw_lag * 0.15f);
    Mat3_FromFrameAngles(&aim_rot, &accel_frame, cam_pitch, cam_yaw, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Mat3_MulVec3(&offset, &aim_rot, &offset);

    /* The camera position is the body position plus the offset; the viewport keeps this transform. */
    cam.pos.x = offset.x + body->xform.pos.x;
    cam.pos.y = offset.y + body->xform.pos.y;
    cam.pos.z = offset.z + body->xform.pos.z;
    vp->cam_xf = cam;

    if (unit->cam_mode > 1) {
        vp->cam_tilt = CAM_LAG_RESET;
    } else if (Entity_HasCamView(ent) != 0) {
        if (unit->weapon == 1 && Entity_GetCamView(ent, &view_lo, &view_hi, &view_angle) != 0
            && unit->cam_index != 0) {
            if ((s32)view_angle > 0x8000) {
                view_angle -= 0x10000;
            }
            /* Where the camera angle lies between the two view limits, mapped to 0..1 and damped. */
            view_frac = (f32)(s32)(view_angle - (u32)view_lo) / (f32)(s32)(view_hi - view_lo);
            view_frac = (view_frac - 0.5f) * 2.0f;
            if (0.0f > view_frac) {
                view_frac = 0.0f;
            }
            if (view_frac > 1.0f) {
                view_frac = 1.0f;
            }
            view_frac = view_frac * 0.95f;

            if (body->model != NULL) {
                if (body->node_flags & MESH_NODE_POS_SET) {
                    Xmtrx_LoadTransform(&body->xform);
                    Xmtrx_TranslateNeg(&((Mesh *)body->model)->offset);
                    Xmtrx_StoreTranslation(focus);
                } else {
                    *focus = body->xform.pos;
                }
            }

            focus->x = focus->x - cam.pos.x;
            focus->y = focus->y - cam.pos.y;
            focus->z = focus->z - cam.pos.z;
            offset = body_up;
            dot = Vec3_Dot(&offset, focus);
            cam.pos.x = cam.pos.x + dot * view_frac * offset.x;
            cam.pos.y = cam.pos.y + dot * view_frac * offset.y;
            cam.pos.z = cam.pos.z + dot * view_frac * offset.z;
        }

        /* Aim: the offset from the camera to the viewport's aim point, made perpendicular to the camera's x axis. */
        range = sh4_fsqrt_rm(g_weaponRangeSq[unit->slots[1].level]);
        offset.x = vp->aim_point.x - cam.pos.x;
        offset.y = vp->aim_point.y - cam.pos.y;
        offset.z = vp->aim_point.z - cam.pos.z;
        *focus = column_of(&cam.rot, 0);
        dot = Vec3_Dot(&offset, focus);
        offset.x = offset.x - dot * focus->x;
        offset.y = offset.y - dot * focus->y;
        offset.z = offset.z - dot * focus->z;
        Vec3_Normalize(&offset, &offset);

        dot_z = Vec3_DotXyz(&offset, cam.rot.row[0].z, cam.rot.row[1].z, cam.rot.row[2].z);
        angle = sh4_ftrc(Math_Acos(dot_z) * 10430.378f);
        if (angle > 0x8000) {
            angle -= 0x10000;
        }
        if (unit->weapon == 3) {
            angle = 0;
        }
        dot_y = Vec3_DotXyz(&offset, cam.rot.row[0].y, cam.rot.row[1].y, cam.rot.row[2].y);
        if (0.0f > dot_y) {
            angle = -angle;
        }

        frac = ((vp->hud_rect[1] - (f32)vp->screen_y) + range) / (f32)vp->screen_h;
        atan_angle = Math_Atan2(g_frustumSlopeY - frac, 1.0f);
        limit = sh4_ftrc(atan_angle * 10430.378f);
        limit = sh4_ftrc((f32)limit * 1.0f);

        if (Math_AbsInt(angle) > limit) {
            if (angle < -0x1000 && unit->weapon == 2) {
                angle = -0x1000;
            }
            if (angle < 0) {
                limit = -limit;
            }
            if (vp->cam_tilt == CAM_LAG_RESET) {
                vp->cam_tilt = limit - angle;
            } else {
                vp->cam_tilt = sh4_ftrc(0.25f * (f32)((limit - angle) - vp->cam_tilt) + (f32)vp->cam_tilt);
            }
        } else if (vp->cam_tilt == CAM_LAG_RESET) {
            vp->cam_tilt = 0;
        } else {
            vp->cam_tilt = sh4_ftrc(0.75f * (f32)vp->cam_tilt);
        }

        Mat3_SetRotX(&tilt, vp->cam_tilt);
        Mat3_Mul(&cam.rot, &cam.rot, &tilt);
    }

    if (vp->mount_override != 0 || unit->cam_index != 0) {
        Camera_CollideAndAttach(&cam, view, 1.5f);
    }
    Camera_SetTransform(&cam);
}
