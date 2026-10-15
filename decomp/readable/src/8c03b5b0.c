#include "game.h"

/* Clears the sign bit of x. */
static f32 fabs_f(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* While the player's unit drives forward fast enough, its guns follow the crosshair instead of the input.
 * Returns 1 when it set the gun's target. Otherwise returns 0, and *backward_target is the target that a
 * backward input uses. */
static int aim_gun_at_crosshair(Entity *e, UnitExt *unit, AimNode *node, const UnitGunPitchDef *gun, f32 input,
                                s32 *backward_target)
{
    Viewport *vp;
    RigidBody *body;
    f32 threshold;
    f32 along;
    f32 ratio;
    f32 weapon_range;
    f32 slope;
    s32 angle;
    s32 neg_angle;
    s32 current;

    if ((e->state_flags & ENTITY_STATE_PLAYER) == 0u) {
        return 0;
    }
    if (e->desc->kind != ENTITY_KIND_UNIT_K10) {
        return 0;
    }
    vp = (Viewport *)unit->player;
    if (vp == NULL) {
        return 0;
    }

    /* Speed along the body's forward axis (its third rotation column). */
    body = e->body;
    along = Vec3_DotXyz(&body->dyn.velocity, body->xform.rot.row[0].z, body->xform.rot.row[1].z,
                        body->xform.rot.row[2].z);
    if (along < 0.0f) {
        return 0;
    }
    threshold = (g_sceneIsGroup9 != 0u) ? 0.59999996f : 0.25f;
    ratio = along / unit->k10_speed_fwd;
    if (!(ratio > threshold)) {
        return 0;
    }

    Projection_Apply((Projection *)((u8 *)vp + 0x0c));
    Camera_SetTransform((const Transform *)((u8 *)vp + 0x184));

    weapon_range = 0.0f;
    if (unit->weapon == 1) {
        weapon_range = sh4_fsqrt_rm(g_weaponRangeSq[unit->slots[1].level]);
    }

    /* vp + 0x78 is a float the Viewport declaration does not name. */
    slope = g_frustumSlopeY
        - ((*(f32 *)((u8 *)vp + 0x78) - (f32)VIEWPORT_SCREEN_Y(vp)) + weapon_range) / (f32)VIEWPORT_SCREEN_H(vp);
    angle = sh4_ftrc(Math_Atan2(slope, 1.0f) * 10430.378f);
    neg_angle = sh4_ftrc(-(f32)angle);
    *backward_target = neg_angle;

    current = node->current;
    if (current > 0x8000) {
        current -= 0x10000;
    }
    if (current < neg_angle && !(input > 0.0f)) {
        AimNode_SetTarget(node, gun->speed, (u32)neg_angle);
        return 1;
    }
    return 0;
}

/* Turns each gun pitch joint of a unit toward its gun's target: the input (-1..1) sets the angle, or the
 * player's crosshair does while the player's unit drives. */
void Unit_UpdateGunPitch(Entity *e, f32 input)
{
    UnitExt *unit = e->ext.unit;
    UnitDef *def = unit->def;
    UnitSlots *slots;
    JointPose *poses;
    AimNode *nodes;
    const UnitGunPitchDef *guns;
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
    guns = def->gun_pitch;

    for (i = 0; i < count; i++) {
        AimNode *node = &nodes[i];
        const UnitGunPitchDef *gun = &guns[i];
        s32 backward_target = -gun->angle_neg;

        poses[1 + gun->joint].rot_x = (s16)AimNode_Step(node);
        if (aim_gun_at_crosshair(e, unit, node, gun, input, &backward_target)) {
            continue;
        }
        if (input == 0.0f) {
            AimNode_SetTarget(node, 0, 0);
        } else {
            s32 speed = sh4_ftrc((f32)gun->speed * fabs_f(input));
            s32 target = (input > 0.0f) ? -gun->angle_pos : backward_target;

            AimNode_SetTarget(node, speed, (u32)target);
        }
    }
}
