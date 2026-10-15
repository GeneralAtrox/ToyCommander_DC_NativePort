#include "game.h"

static f32 drive_k11_abs(f32 x)
{
    return x < 0.0f ? -x : x;
}

/* RigidBody word 0x140: the K11 thrust (Body_SetK11Thrust). Not declared on RigidBody. */
static f32 drive_k11_thrust(const RigidBody *body)
{
    return *(const f32 *)((const u8 *)body + 0x140);
}

/* Lets go of the landing hold: the unit is no longer tilted and its body is stabilized. */
static void drive_k11_release_hold(Entity *unit, RigidBody *body)
{
    unit->state_flags &= ~ENTITY_STATE_HOLD_TILT;
    Body_UseStabilizeStep(body);
}

/* A unit already holding: the throttle follows the landing until both wheels are down again. */
static void drive_k11_update_held(Entity *unit, RigidBody *body, UnitExt *ext, f32 reverse, f32 accel)
{
    RampedValue *throttle = &ext->throttle;

    ext->pitch_input = 0.0f;
    if (Unit_FirstTwoWheelsOnGround(unit) == 0) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks * 2, 1.0f);
        drive_k11_release_hold(unit, body);
    }

    if (drive_k11_thrust(body) > 0.0f) {
        if (reverse > 0.0f) {
            Ramp_SetTarget(throttle, ext->ramp_ticks_down * 2, 0.0f);
            return;
        }
        Ramp_SetTarget(throttle, ext->track_ramp_ticks, accel);
        if (!(BODY_K11_THRUST_LOW(body) > drive_k11_thrust(body))) {
            drive_k11_release_hold(unit, body);
        }
    } else if (accel > 0.0f) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks, 1.0f);
    }
}

/* Starts the landing hold when the unit is braking on low thrust, with both front wheels down and nearly
 * upright. Returns 1 when the hold starts. */
static s32 drive_k11_can_start_hold(Entity *unit, RigidBody *body, f32 reverse)
{
    if (!(reverse > 0.0f)) {
        return 0;
    }
    if (drive_k11_thrust(body) > BODY_K11_THRUST_LOW(body)) {
        return 0;
    }
    if (Unit_FirstTwoWheelsOnGround(unit) == 0) {
        return 0;
    }
    if (Mat3_ColumnYWithinAngle(&unit->ext.base->accel_dir, &body->xform.rot, 5000) == 0) {
        return 0;
    }
    return 1;
}

static void drive_k11_start_hold(Entity *unit, RigidBody *body, UnitExt *ext)
{
    unit->state_flags |= ENTITY_STATE_HOLD_TILT;
    AimNode_SetTarget(UNIT_ROLL_NODE(ext), 0x8000, 0u);
    ext->pitch_input = 0.0f;
    Ramp_SetTarget(&ext->throttle, ext->track_ramp_ticks * 4, 0.0f);
    Body_UseK11Step(body);
    Unit_PlayActionSound(unit);
    Unit_RumbleTap(unit);
}

/* The throttle ramp of a unit that is not holding: bonus time, the pedals, or neither pedal pressed. */
static void drive_k11_update_throttle(Entity *unit, UnitExt *ext, f32 reverse, f32 accel)
{
    RampedValue *throttle = &ext->throttle;

    if ((unit->state_flags & ENTITY_STATE_BONUS_TIME) != 0u) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks / 4, 1.0f);
        return;
    }
    if (reverse == 0.0f && accel == 0.0f) {
        Ramp_SetTarget(throttle, ext->ramp_ticks_down, 0.59999996f);
        return;
    }
    if (reverse > 0.0f) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks / 2, 0.25f);
        return;
    }
    if (accel > 0.0f) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks, 1.0f);
    }
}

/* Pitch input from the stick's y axis, dead zone 0.01; inverted unless the option is off or in game mode 0. */
static void drive_k11_set_pitch(UnitExt *ext, PadState *pad)
{
    if (0.01f > drive_k11_abs(pad->stick_y)) {
        ext->pitch_input = 0.0f;
        return;
    }
    if (g_optInvertYA != 0 && g_gameMode == 0) {
        ext->pitch_input = pad->stick_y;
    } else {
        ext->pitch_input = -pad->stick_y;
    }
}

/* Steer input from the stick's x axis, dead zone 0.01. */
static void drive_k11_set_steer(UnitExt *ext, PadState *pad)
{
    if (0.01f > drive_k11_abs(pad->stick_x)) {
        ext->steer_input = 0.0f;
    } else {
        ext->steer_input = pad->stick_x;
    }
}

/* Drives a kind-11 unit from the player's pedals and stick: the throttle ramp, the landing hold, and the
 * pitch and steer inputs. */
void Player_DriveK11(s32 index, Entity *unit)
{
    Viewport *vp = &g_viewports[index];
    RigidBody *body = unit->body;
    UnitExt *ext = unit->ext.unit;
    PadState *pad = vp->pad;
    f32 reverse = 0.0f;
    f32 accel = 0.0f;

    Player_ReadPedals(vp, &reverse, &accel);

    if ((unit->state_flags & ENTITY_STATE_HOLD_TILT) != 0u) {
        drive_k11_update_held(unit, body, ext, reverse, accel);
    } else if (drive_k11_can_start_hold(unit, body, reverse)) {
        drive_k11_start_hold(unit, body, ext);
    } else {
        drive_k11_update_throttle(unit, ext, reverse, accel);
        drive_k11_set_pitch(ext, pad);
    }
    drive_k11_set_steer(ext, pad);
}
