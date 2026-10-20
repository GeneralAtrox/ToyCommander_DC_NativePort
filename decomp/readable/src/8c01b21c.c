#include "game.h"

static f32 fabs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* A unit with wheels on the ground: drive its throttle from the pedals (or brake). */
static void drive_k10_on_ground(Entity *unit, UnitExt *ext, f32 reverse, f32 accel)
{
    RampedValue *throttle = &ext->throttle;

    if ((unit->state_flags & ENTITY_STATE_BONUS_TIME) != 0u) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks / 4, 1.0f);
        UNIT_K10_BRAKING(ext) = 0u;
        return;
    }

    if (accel == 0.0f && reverse == 0.0f && UNIT_K10_BRAKING(ext) == 0u) {
        Ramp_SetTarget(throttle, ext->ramp_ticks_down, 0.0f);
        return;
    }

    if (accel > 0.0f && reverse == 0.0f) {
        if (throttle->value < 0.0f) {
            Ramp_SetTarget(throttle, ext->track_ramp_ticks / 2, 0.0f);
        } else {
            Ramp_SetTarget(throttle, ext->track_ramp_ticks, accel);
        }
    }

    if (throttle->value > 0.0f) {
        if (reverse > 0.0f) {
            if (accel == 0.0f) {
                Ramp_SetTarget(throttle, ext->track_ramp_ticks / 2, 0.0f);
            } else {
                Ramp_SetTarget(throttle, ext->ramp_ticks_down, 0.0f);
            }
            UNIT_K10_BRAKING(ext) = 1u;
        } else {
            UNIT_K10_BRAKING(ext) = 0u;
        }
        return;
    }

    if (UNIT_K10_BRAKING(ext) != 0u) {
        UNIT_K10_BRAKING(ext) = 0u;
        return;
    }

    if (reverse > 0.0f && accel == 0.0f) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks / 2, -reverse);
        return;
    }

    if (throttle->value < 0.0f && reverse > 0.0f && accel > 0.0f) {
        Ramp_SetTarget(throttle, ext->ramp_ticks_down / 2, 0.0f);
    }
}

/* A unit in the air: ease the throttle back, or hold it when a target is set. */
static void drive_k10_airborne(UnitExt *ext)
{
    RampedValue *throttle = &ext->throttle;

    if (throttle->target == 0.0f) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks / 2, 0.0f);
    } else {
        Ramp_SetTarget(throttle, ext->ramp_ticks_down * 2, throttle->value * 0.25f);
    }
}

/* Reads the player's pedals and drives a kind 10 unit with them: throttle, steering and pitch inputs. */
void Player_DriveK10(s32 index, Entity *unit)
{
    Viewport *vp = &g_viewports[index];
    UnitExt *ext = ENTITY_UNIT(unit);
    PadState *pad;
    f32 reverse;
    f32 accel;

    Player_ReadPedals(vp, &reverse, &accel);

    if (ext->beam_mask != 0u) {
        drive_k10_on_ground(unit, ext, reverse, accel);
    } else {
        drive_k10_airborne(ext);
    }

    pad = vp->pad;

    if (fabs_f32(pad->stick_x) < 0.01f) {
        ext->steer_input = 0.0f;
    } else if (g_optReverseSteer != 0 && ext->throttle.value < 0.0f && g_gameMode == 0) {
        ext->steer_input = -pad->stick_x;
    } else {
        ext->steer_input = pad->stick_x;
    }

    if (fabs_f32(pad->stick_y) < 0.01f) {
        ext->pitch_input = 0.0f;
    } else {
        ext->pitch_input = pad->stick_y;
    }
}
