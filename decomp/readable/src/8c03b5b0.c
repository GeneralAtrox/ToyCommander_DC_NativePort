#include "game.h"

/* |x| by clearing the sign bit. */
static f32 abs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* While the entity is the player's unit moving forward fast enough, the gun pitch aims at the player's view: this sets
 * the view's projection and camera, and returns the pitch angle to aim at (as the joint angle wants it, negated).
 * Returns 0 when the unit does not aim from the view. */
static s32 gun_pitch_view_target(Entity *e, s32 *target)
{
    UnitExt *unit = e->ext.unit;
    RigidBody *body = e->body;
    Viewport *player = unit->player;
    f32 forward_speed;
    f32 threshold;
    f32 ratio;
    f32 range;
    f32 slope;
    f32 angle;
    s32 pitch_units;

    if ((e->state_flags & ENTITY_STATE_PLAYER) == 0) {
        return 0;
    }
    if (e->desc->kind != UNIT_KIND_K10) {
        return 0;
    }
    if (player == NULL) {
        return 0;
    }

    forward_speed = Vec3_DotXyz(&body->dyn.velocity,
                                body->xform.rot.row[0].z,
                                body->xform.rot.row[1].z,
                                body->xform.rot.row[2].z);
    if (0.0f > forward_speed) {
        return 0;
    }

    if (g_sceneIsGroup9 == 0) {
        threshold = 0.25f;
    } else {
        threshold = 0.59999996f;
    }
    ratio = forward_speed / unit->k10_speed_fwd;
    if (!(ratio > threshold)) {
        return 0;
    }

    Projection_Apply(VIEWPORT_PROJ(player));
    Camera_SetTransform(&player->cam_xf);

    range = 0.0f;
    if (unit->weapon == 1) {
        range = sh4_fsqrt_rm(g_weaponRangeSq[unit->slots[1].level]);
    }
    slope = (player->hud_rect[1] - (f32)player->screen_y) + range;
    slope = slope / (f32)player->screen_h;
    angle = Math_Atan2(g_frustumSlopeY - slope, 1.0f);

    pitch_units = sh4_ftrc(angle * 10430.378f);
    *target = sh4_ftrc(-(f32)pitch_units);
    return 1;
}

/* Sets the gun pitch joints of a unit from the input: each joint's angle is written into the pose, and its aim node
 * is turned toward the view's pitch (player) or toward the input. */
void Unit_UpdateGunPitch(Entity *e, f32 input)
{
    UnitExt *unit = e->ext.unit;
    UnitDef *def = unit->def;
    UnitSlots *slots;
    JointPose *poses;
    AimNode *nodes;
    const UnitGunPitchDef *joints;
    s32 count;
    s32 i;

    if (def == NULL) {
        return;
    }
    count = def->gun_pitch_count;
    if (count == 0) {
        return;
    }

    slots = unit->slots_info;
    poses = Entity_GetJointPoses(e);
    nodes = slots->gun_pitch;
    joints = def->gun_pitch;

    for (i = 0; i < count; i++) {
        const UnitGunPitchDef *joint = &joints[i];
        AimNode *node = &nodes[i];
        u32 neg_angle;
        s32 view_target;

        poses[joint->joint + 1].rot_x = (s16)AimNode_Step(node);

        neg_angle = (u32)joint->angle_neg;
        if (gun_pitch_view_target(e, &view_target)) {
            s32 current = node->current;

            neg_angle = 0u - (u32)view_target;
            if (current > 0x8000) {
                current -= 0x10000;
            }
            if (current < view_target && !(input > 0.0f)) {
                AimNode_SetTarget(node, joint->speed, (u32)view_target);
                continue;
            }
        }

        if (input == 0.0f) {
            AimNode_SetTarget(node, 0, 0u);
        } else {
            s32 rate = sh4_ftrc((f32)joint->speed * abs_f32(input));
            u32 angle;

            if (input > 0.0f) {
                angle = (u32)joint->angle_pos;
            } else {
                angle = neg_angle;
            }
            AimNode_SetTarget(node, rate, 0u - angle);
        }
    }
}
