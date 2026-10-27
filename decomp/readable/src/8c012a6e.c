#include "game.h"

/* Rotates the camera's orientation about its first axis by `reach` of the tilt angle into candidate. */
static void Camera_TiltTo(Transform *cam, Transform *candidate, Mat3 *tilt, f32 reach, s32 angle, f32 pass9, f32 pass11)
{
    f32 scaled = (f32)angle * reach;
    s32 turn = sh4_ftrc(-scaled);

    Mat3_Transpose(tilt, &cam->rot);
    Mat3_FromAxisAngle(tilt, &tilt->row[0], turn, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, pass9, 0.0f, pass11);
    Mat3_Mul(&candidate->rot, tilt, &cam->rot);
}

/* Keeps the chase camera of a viewport out of walls: aims it at the followed unit's body shape,
 * pulls it back along the view when something blocks the line of sight, then follows smoothly. */
void Camera_CollideAndAttach(Transform *cam, s32 view, f32 rate)
{
    Viewport *vp = &g_viewports[view];
    Entity *ent = vp->followed;
    RigidBody *body = ent->body;
    UnitExt *unit = ent->ext.unit;
    const BodyShape *shape = body->shapes;
    u32 *blockTimes = (u32 *)((u8 *)vp + 0x244); /* [0] 0x244, [1] 0x248: viewport words without fields */
    Mat3 invRot;
    Mat3 tilt;
    Transform candidate;
    Vec3 pivot = {0.0f, 0.0f, 0.0f};
    Vec3 pivotBase;
    Vec3 anchor;
    Vec3 camPos;
    Vec3 offset;
    Vec3 rayHit;
    Vec3 hit;
    Vec3 probeFrom;
    Vec3 probeTo;
    Vec3 clearPos;
    f32 camHeight;
    f32 tiltDot;
    f32 reach;
    s32 angle;
    s32 behind;
    s32 hitA;
    s32 hitB;
    s32 anyHit;
    s32 blocked;
    s32 attach;
    f32 axisDot;
    f32 scaledHeight;

    Mat3_Transpose(&invRot, &body->xform.rot);

    if (body->model != NULL) {
        if ((body->node_flags & 1) != 0) {
            Xmtrx_LoadTransform(&body->xform);
            Xmtrx_TranslateNeg(&body->model->offset);
            Xmtrx_StoreTranslation(&pivot);
        } else {
            pivot = body->xform.pos;
        }
    }

    pivot.x = pivot.x + shape->box_center.x;
    pivot.y = pivot.y + shape->box_center.y;
    pivot.z = pivot.z + shape->box_center.z;
    pivotBase = pivot;
    camPos = vp->cam_xf.pos;

    anchor.x = pivot.x - camPos.x;
    anchor.y = pivot.y - camPos.y;
    anchor.z = pivot.z - camPos.z;
    tiltDot = Vec3_Dot(&anchor, &invRot.row[1]);

    anchor.x = pivot.x - cam->pos.x;
    anchor.y = pivot.y - cam->pos.y;
    anchor.z = pivot.z - cam->pos.z;
    camHeight = Vec3_Dot(&anchor, &invRot.row[1]);

    behind = (0.0f > camHeight);
    scaledHeight = camHeight * 1.0f;
    probeFrom.x = sh4_fmac(scaledHeight, invRot.row[1].x, cam->pos.x);
    probeFrom.y = sh4_fmac(scaledHeight, invRot.row[1].y, cam->pos.y);
    probeFrom.z = sh4_fmac(scaledHeight, invRot.row[1].z, cam->pos.z);
    {
        f32 farHeight = camHeight * 1.25f;

        probeTo.x = sh4_fmac(farHeight, invRot.row[1].x, cam->pos.x);
        probeTo.y = sh4_fmac(farHeight, invRot.row[1].y, cam->pos.y);
        probeTo.z = sh4_fmac(farHeight, invRot.row[1].z, cam->pos.z);
    }

    if (Grid_Raycast(&hit, vp->followed, &probeFrom, &cam->pos, 0.0f, probeTo.z) != 0) {
        clearPos = hit;
    } else {
        clearPos = cam->pos;
    }
    if (Grid_Raycast(&hit, vp->followed, &probeFrom, &probeTo, 0.0f, probeTo.z) != 0) {
        probeTo = hit;
    }

    axisDot = Vec3_Dot(&invRot.row[1], &shape->axes.row[1]);
    if (0.0f > axisDot) {
        f32 step = rate * shape->size.y;
        f32 backStep = -step;
        f32 half;
        f32 halfBack;
        f32 cosine;

        pivot.x = sh4_fmac(backStep, shape->axes.row[1].x, pivot.x);
        pivot.y = sh4_fmac(backStep, shape->axes.row[1].y, pivot.y);
        pivot.z = sh4_fmac(backStep, shape->axes.row[1].z, pivot.z);
        half = shape->size.y * 0.5f;
        halfBack = -half;
        pivotBase.x = sh4_fmac(halfBack, shape->axes.row[1].x, pivotBase.x);
        pivotBase.y = sh4_fmac(halfBack, shape->axes.row[1].y, pivotBase.y);
        pivotBase.z = sh4_fmac(halfBack, shape->axes.row[1].z, pivotBase.z);
        cosine = Vec3_DotXyz(&shape->axes.row[1], cam->rot.row[0].y, cam->rot.row[1].y, cam->rot.row[2].y);
        angle = sh4_ftrc(Math_Acos(-cosine) * 10430.378f);
    } else {
        f32 step = rate * shape->size.y;
        f32 half;
        f32 cosine;

        pivot.x = sh4_fmac(step, shape->axes.row[1].x, pivot.x);
        pivot.y = sh4_fmac(step, shape->axes.row[1].y, pivot.y);
        pivot.z = sh4_fmac(step, shape->axes.row[1].z, pivot.z);
        half = shape->size.y * 0.5f;
        pivotBase.x = sh4_fmac(half, shape->axes.row[1].x, pivotBase.x);
        pivotBase.y = sh4_fmac(half, shape->axes.row[1].y, pivotBase.y);
        pivotBase.z = sh4_fmac(half, shape->axes.row[1].z, pivotBase.z);
        cosine = Vec3_DotXyz(&shape->axes.row[1], cam->rot.row[0].y, cam->rot.row[1].y, cam->rot.row[2].y);
        angle = sh4_ftrc(Math_Acos(cosine) * 10430.378f);
    }

    {
        f32 depth = shape->size.z * 0.75f;

        pivot.x = sh4_fmac(depth, shape->axes.row[2].x, pivot.x);
        pivot.y = sh4_fmac(depth, shape->axes.row[2].y, pivot.y);
        pivot.z = sh4_fmac(depth, shape->axes.row[2].z, pivot.z);
    }
    anchor = pivot;

    hitA = Grid_Raycast(&hit, vp->followed, &pivotBase, &cam->pos, 0.0f, pivot.z);
    hitB = Grid_Raycast(&hit, vp->followed, &pivot, &cam->pos, 0.0f, pivot.z);
    anyHit = hitA | hitB;
    Viewport_AttachCamera(view, cam);
    blocked = Grid_ShapeHitsBlocker((const BodyShape *)&vp->cam_state_a);

    if (hitB != 0 && blocked == 0) {
        if (vp->value_240 == 0) {
            vp->value_240 = (s32)g_gameTime;
        }
        if (vp->value_240 == -1) {
            vp->value_240 = (s32)(g_gameTime - 1001);
        }
    } else {
        vp->value_240 = 0;
    }
    if (blocked != 0) {
        blockTimes[0] = g_gameTime;
    }

    if (vp->mount_override > 0) {
        if (blocked != 0 || anyHit != 0) {
            blockTimes[1] = 0;
        } else {
            if (blockTimes[1] == 0) {
                blockTimes[1] = g_gameTime;
            }
            if (g_gameTime > blockTimes[1] + 500) {
                unit->cam_index = vp->mount_override;
                vp->mount_override = 0;
                blockTimes[1] = 0;
            }
        }
        Entity_GetCamMount(vp->followed, cam, unit->cam_mode, unit->cam_index);
        vp->bump_on = 0;
        vp->bump_dist = 0.0f;
    } else if (blocked != 0 || anyHit != 0) {
        attach = 1;
        if (behind != 0) {
            while (Vec3_DistanceSq(&clearPos, &probeTo) > 1.0f) {
                CamVec_Lerp(&candidate.pos, &clearPos, &probeTo, 0.5f);
                CamVec_Diff(&offset, &candidate.pos, &camPos);
                reach = Vec3_Dot(&offset, &invRot.row[1]) / tiltDot;
                Camera_TiltTo(cam, &candidate, &tilt, reach, angle, shape->axes.row[2].x, scaledHeight);
                Viewport_AttachCamera(view, &candidate);
                /* (offset is the loop's scratch vector) */
                blocked = Grid_ShapeHitsBlocker((const BodyShape *)&vp->cam_state_a);
                if (blocked == 0 && Grid_Raycast(&rayHit, vp->followed, &pivotBase, &candidate.pos, 0.0f, pivot.z) == 0) {
                    probeTo = candidate.pos;
                } else {
                    clearPos = candidate.pos;
                }
            }
            candidate.pos = probeTo;
            CamVec_Diff(&offset, &candidate.pos, &camPos);
            reach = Vec3_Dot(&offset, &invRot.row[1]) / tiltDot;
            Camera_TiltTo(cam, &candidate, &tilt, reach, angle, shape->axes.row[2].x, scaledHeight);
            hitA = Grid_Raycast(&rayHit, vp->followed, &pivotBase, &candidate.pos, 0.0f, pivot.z);
            Viewport_AttachCamera(view, &candidate);
            blocked = Grid_ShapeHitsBlocker((const BodyShape *)&vp->cam_state_a);
            if (hitA == 0 && blocked == 0) {
                attach = 0;
                cam->pos = candidate.pos;
                vp->bump_on = 1;
            } else if (vp->bump_dist != 0.0f) {
                CamVec_MulAdd(&cam->pos, &camPos, &invRot.row[1], -vp->bump_dist);
            }
        }

        hitA = Grid_Raycast(&hit, vp->followed, &pivot, &cam->pos, 0.0f, pivot.z);
        Viewport_AttachCamera(view, cam);
        blocked = Grid_ShapeHitsBlocker((const BodyShape *)&vp->cam_state_a);
        if (attach != 0) {
            if (blocked != 0 ||
                (hitA != 0 && (g_gameTime > (u32)vp->value_240 + 1000 || g_gameTime < blockTimes[0] + 1000))) {
                s32 step;

                vp->bump_on = 0;
                candidate.rot = cam->rot;
                rayHit = (hitA != 0) ? hit : cam->pos;
                step = 0;
                do {
                    CamVec_Lerp(&candidate.pos, &rayHit, &pivot, (f32)step * 0.099999994f);
                    Viewport_AttachCamera(view, &candidate);
                    blocked = Grid_ShapeHitsBlocker((const BodyShape *)&vp->cam_state_a);
                    if (blocked == 0) {
                        break;
                    }
                    step++;
                } while (step <= 10);
                cam->pos = candidate.pos;
                Viewport_AttachCamera(view, cam);
                blocked = Grid_ShapeHitsBlocker((const BodyShape *)&vp->cam_state_a);
                if (blocked != 0) {
                    vp->mount_override = unit->cam_index;
                    unit->cam_index = 0;
                    Entity_GetCamMount(ent, cam, unit->cam_mode, unit->cam_index);
                }
            }
        }
    }

    Camera_SmoothFollow(cam, vp, &camPos, &anchor, &invRot, (u32)(uintptr_t)&shape->center, angle, tiltDot);
}
