#include "game.h"

/* The FPU runs with FPSCR.DN=1: a denormal operand counts as a signed zero, a denormal result becomes one. */
static f32 dn(f32 x)
{
    u32 bits = *(u32 *)&x;
    if ((bits & 0x7f800000u) == 0u) {
        bits &= 0x80000000u;
        return *(f32 *)&bits;
    }
    return x;
}

static f32 fadd(f32 a, f32 b)
{
    return dn(dn(a) + dn(b));
}

static f32 fsub(f32 a, f32 b)
{
    return dn(dn(a) - dn(b));
}

static f32 fmul(f32 a, f32 b)
{
    return dn(dn(a) * dn(b));
}

static f32 fdiv(f32 a, f32 b)
{
    return dn(dn(a) / dn(b));
}

/* Pulls a viewport's camera in front of walls between the followed unit and the camera:
 * it tests the line of sight, slides the camera toward the unit when blocked, and attaches it. */
void Camera_CollideAndAttach(Transform *cam, s32 view, f32 rate)
{
    /* Viewport records are 0x26c bytes apart. Fields without a declared name are read at their offsets. */
    Viewport *vp = (Viewport *)((u8 *)&g_viewports[0] + (u32)view * 0x26cu);
    Entity *ent = *(Entity **)((u8 *)vp + 0x84);
    u8 *ext = *(u8 **)((u8 *)ent + 0x10c);
    Transform *body = *(Transform **)((u8 *)ent + 0x108);
    Mesh *model = *(Mesh **)((u8 *)body + 0x34);
    u8 *shape = *(u8 **)((u8 *)body + 0x3c) + 4;
    const BodyShape *blocker = (const BodyShape *)((u8 *)vp + 0x1c0);
    s32 *mount_override = (s32 *)((u8 *)vp + 0x23c);
    s32 *value_240 = (s32 *)((u8 *)vp + 0x240);
    u32 *blocked_since = (u32 *)((u8 *)vp + 0x244);
    u32 *mount_timer = (u32 *)((u8 *)vp + 0x248);
    s32 *bump_on = (s32 *)((u8 *)vp + 0x250);
    f32 *bump_dist = (f32 *)((u8 *)vp + 0x254);
    s32 *cam_mode = (s32 *)(ext + 0x2b4);
    s32 *cam_index = (s32 *)(ext + 0x2b8);
    Vec3 *shape_center = (Vec3 *)(shape + 0x10);
    Vec3 *axis_y = (Vec3 *)(shape + 0x28);
    Vec3 *axis_z = (Vec3 *)(shape + 0x34);
    f32 half_y = *(f32 *)(shape + 0x44);
    f32 half_z;
    Mat3 body_rot_t = { 0 };
    Mat3 spin = { 0 };
    Transform attach = { 0 };
    Vec3 view_dir = { 0 };
    Vec3 center = { 0 };
    Vec3 center_snap = { 0 };
    Vec3 cam_pos_copy = { 0 };
    Vec3 pivot_near = { 0 };
    Vec3 pivot_far = { 0 };
    Vec3 hit_near = { 0 };
    Vec3 hit = { 0 };
    Vec3 start = { 0 };
    /* anchor is also the first direction scratch: the original reuses that stack slot. */
    Vec3 anchor = { 0 };
    Vec3 dir = { 0 };
    f32 dot_vp;
    f32 dot_cam;
    f32 dot_axis;
    f32 dot_xyz;
    f32 k;
    f32 step;
    f32 snap_step;
    f32 scale;
    f32 angle;
    s32 roll;
    s32 below;
    s32 blocked;
    s32 blocked_far;
    s32 blocked_b;
    s32 blocked_c;
    s32 blocked_d;
    s32 blocked_e;
    s32 hit_any;
    s32 hit_here;
    s32 ray;
    s32 search;
    s32 restart;
    s32 i;

    Mat3_Transpose(&body_rot_t, &body->rot);
    view_dir = body_rot_t.row[1];

    if (model != NULL) {
        if (MESH_NODE_FLAGS(body) & MESH_NODE_POS_SET) {
            Xmtrx_LoadTransform(body);
            Xmtrx_TranslateNeg(&model->offset);
            Xmtrx_StoreTranslation(&center);
        } else {
            center = body->pos;
        }
    }
    center.x = fadd(center.x, shape_center->x);
    center.y = fadd(center.y, shape_center->y);
    center.z = fadd(center.z, shape_center->z);
    center_snap = center;

    cam_pos_copy = *(Vec3 *)((u8 *)vp + 0x1a8);
    cam_pos_copy.x = dn(cam_pos_copy.x);
    cam_pos_copy.y = dn(cam_pos_copy.y);
    cam_pos_copy.z = dn(cam_pos_copy.z);
    anchor.x = fsub(center.x, cam_pos_copy.x);
    anchor.y = fsub(center.y, cam_pos_copy.y);
    anchor.z = fsub(center.z, cam_pos_copy.z);
    dot_vp = Vec3_Dot(&anchor, &view_dir);

    anchor.x = fsub(center.x, cam->pos.x);
    anchor.y = fsub(center.y, cam->pos.y);
    anchor.z = fsub(center.z, cam->pos.z);
    dot_cam = Vec3_Dot(&anchor, &view_dir);
    below = (dn(dot_cam) < 0.0f);

    pivot_near.x = fadd(cam->pos.x, fmul(dot_cam, view_dir.x));
    pivot_near.y = fadd(cam->pos.y, fmul(dot_cam, view_dir.y));
    pivot_near.z = fadd(cam->pos.z, fmul(dot_cam, view_dir.z));

    k = fmul(dot_cam, 1.25f);
    pivot_far.x = fadd(cam->pos.x, fmul(k, view_dir.x));
    pivot_far.y = fadd(cam->pos.y, fmul(k, view_dir.y));
    pivot_far.z = fadd(cam->pos.z, fmul(k, view_dir.z));

    blocked = Grid_Raycast(&hit, ent, &pivot_near, &cam->pos, 0.0f, pivot_far.z);
    if (blocked == 0) {
        hit_near = cam->pos;
    } else {
        hit_near = hit;
    }
    blocked = Grid_Raycast(&hit, ent, &pivot_near, &pivot_far, 0.0f, pivot_far.z);
    if (blocked != 0) {
        pivot_far = hit;
    }

    dot_axis = dn(Vec3_Dot(&view_dir, axis_y));
    if (dot_axis < 0.0f) {
        step = -fmul(rate, half_y);
        snap_step = -fmul(half_y, 0.5f);
        center.x = fadd(center.x, fmul(step, axis_y->x));
        center.y = fadd(center.y, fmul(step, axis_y->y));
        center.z = fadd(center.z, fmul(step, axis_y->z));
        center_snap.x = fadd(center_snap.x, fmul(snap_step, axis_y->x));
        center_snap.y = fadd(center_snap.y, fmul(snap_step, axis_y->y));
        center_snap.z = fadd(center_snap.z, fmul(snap_step, axis_y->z));
        dot_xyz = Vec3_DotXyz(axis_y, cam->rot.row[0].y, cam->rot.row[1].y, cam->rot.row[2].y);
        roll = sh4_ftrc(fmul(Math_Acos(-dot_xyz), 10430.378f));
    } else {
        step = fmul(rate, half_y);
        snap_step = fmul(half_y, 0.5f);
        center.x = fadd(center.x, fmul(step, axis_y->x));
        center.y = fadd(center.y, fmul(step, axis_y->y));
        center.z = fadd(center.z, fmul(step, axis_y->z));
        center_snap.x = fadd(center_snap.x, fmul(snap_step, axis_y->x));
        center_snap.y = fadd(center_snap.y, fmul(snap_step, axis_y->y));
        center_snap.z = fadd(center_snap.z, fmul(snap_step, axis_y->z));
        dot_xyz = Vec3_DotXyz(axis_y, cam->rot.row[0].y, cam->rot.row[1].y, cam->rot.row[2].y);
        roll = sh4_ftrc(fmul(Math_Acos(dot_xyz), 10430.378f));
    }

    half_z = fmul(*(f32 *)(shape + 0x48), 0.75f);
    center.x = fadd(center.x, fmul(half_z, axis_z->x));
    center.y = fadd(center.y, fmul(half_z, axis_z->y));
    center.z = fadd(center.z, fmul(half_z, axis_z->z));
    anchor = center;

    blocked = Grid_Raycast(&hit, ent, &center_snap, &cam->pos, 0.0f, center.z);
    hit_any = blocked;
    blocked_far = Grid_Raycast(&hit, ent, &center, &cam->pos, 0.0f, center.z);
    hit_any = hit_any | blocked_far;
    Viewport_AttachCamera(view, cam);
    blocked_b = Grid_ShapeHitsBlocker(blocker);

    if (blocked_far == 0 || blocked_b != 0) {
        *value_240 = 0;
    } else {
        if (*value_240 == 0) {
            *value_240 = (s32)g_gameTime;
        }
        if (*value_240 == -1) {
            *value_240 = (s32)(g_gameTime - 1001u);
        }
    }
    if (blocked_b != 0) {
        *blocked_since = g_gameTime;
    }

    if (*mount_override > 0) {
        if (blocked_b == 0 && hit_any == 0) {
            if (*mount_timer == 0) {
                *mount_timer = g_gameTime;
            }
            if (g_gameTime <= *mount_timer + 500u) {
                *cam_index = *mount_override;
                *mount_override = 0;
                *mount_timer = 0;
            }
        } else {
            *mount_timer = 0;
        }
        Entity_GetCamMount(ent, cam, *cam_mode, *cam_index);
        *bump_on = 0;
        *bump_dist = 0.0f;
    } else if (blocked_b != 0 || hit_any != 0) {
        search = 1;
        if (below) {
            while (Vec3_DistanceSq(&hit_near, &pivot_far) > 1.0f) {
                CamVec_Lerp(&attach.pos, &hit_near, &pivot_far, 0.5f);
                CamVec_Diff(&dir, &attach.pos, &cam_pos_copy);
                scale = fdiv(Vec3_Dot(&dir, &view_dir), dot_vp);
                Mat3_Transpose(&spin, &cam->rot);
                angle = -fmul((f32)roll, scale);
                Mat3_FromAxisAngle(&spin, &spin.row[0], sh4_ftrc(angle),
                                   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, axis_z->x, 0.0f, fmul(dot_cam, 1.0f));
                Mat3_Mul(&attach.rot, &spin, &cam->rot);
                Viewport_AttachCamera(view, &attach);
                blocked_c = Grid_ShapeHitsBlocker(blocker);
                if (blocked_c != 0) {
                    hit_near = attach.pos;
                } else {
                    ray = Grid_Raycast(&start, ent, &center_snap, &attach.pos, 0.0f, center.z);
                    if (ray != 0) {
                        hit_near = attach.pos;
                    } else {
                        pivot_far = attach.pos;
                    }
                }
            }

            attach.pos = pivot_far;
            CamVec_Diff(&dir, &attach.pos, &cam_pos_copy);
            scale = fdiv(Vec3_Dot(&dir, &view_dir), dot_vp);
            Mat3_Transpose(&spin, &cam->rot);
            angle = -fmul((f32)roll, scale);
            Mat3_FromAxisAngle(&spin, &spin.row[0], sh4_ftrc(angle),
                               0.0f, 0.0f, 0.0f, 0.0f, 0.0f, axis_z->x, 0.0f, fmul(dot_cam, 1.0f));
            Mat3_Mul(&attach.rot, &spin, &cam->rot);
            ray = Grid_Raycast(&start, ent, &center_snap, &attach.pos, 0.0f, center.z);
            Viewport_AttachCamera(view, &attach);
            blocked_c = Grid_ShapeHitsBlocker(blocker);
            if (ray == 0 && blocked_c == 0) {
                search = 0;
                cam->pos = attach.pos;
                *bump_on = 1;
            } else if (dn(*bump_dist) != 0.0f) {
                CamVec_MulAdd(&cam->pos, &cam_pos_copy, &view_dir, -*bump_dist);
            }
        }

        hit_here = Grid_Raycast(&hit, ent, &center, &cam->pos, 0.0f, center.z);
        Viewport_AttachCamera(view, cam);
        blocked_d = Grid_ShapeHitsBlocker(blocker);

        if (search != 0) {
            restart = 1;
            if (blocked_d == 0) {
                if (hit_here == 0) {
                    restart = 0;
                } else if ((u32)*value_240 + 1000u >= g_gameTime &&
                           g_gameTime >= *blocked_since + 1000u) {
                    restart = 0;
                }
            }
            if (restart != 0) {
                *bump_on = 0;
                attach.rot = cam->rot;
                if (hit_here == 0) {
                    start = cam->pos;
                } else {
                    start = hit;
                }
                for (i = 0; i <= 10; i++) {
                    CamVec_Lerp(&attach.pos, &start, &center, fmul((f32)i, 0.099999994f));
                    Viewport_AttachCamera(view, &attach);
                    if (Grid_ShapeHitsBlocker(blocker) == 0) {
                        break;
                    }
                }
                cam->pos = attach.pos;
                Viewport_AttachCamera(view, cam);
                blocked_e = Grid_ShapeHitsBlocker(blocker);
                if (blocked_e != 0) {
                    *mount_override = *cam_index;
                    *cam_index = 0;
                    Entity_GetCamMount(ent, cam, *cam_mode, 0);
                }
            }
        }
    }

    Camera_SmoothFollow(cam, vp, &cam_pos_copy, &anchor, &body_rot_t, (u32)(uintptr_t)shape, roll, dot_vp);
}
