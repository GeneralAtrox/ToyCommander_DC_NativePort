#include "game.h"

static f32 abs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Throttle of a kind-10 unit while its beams are on (UnitExt.beam_mask): the ramp follows the pedals, and the
 * braking flag is set while reversing against forward motion. */
static void DriveK10_Beams(UnitExt *ext, RampedValue *throttle, u32 *braking, f32 reverse, f32 accel)
{
    if (accel == 0.0f && reverse == 0.0f && *braking == 0u) {
        Ramp_SetTarget(throttle, ext->ramp_ticks_down, 0.0f);
        return;
    }

    if (accel > 0.0f && reverse == 0.0f) {
        if (0.0f > throttle->value) {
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
            *braking = 1u;
        } else {
            *braking = 0u;
        }
        return;
    }

    if (*braking != 0u) {
        *braking = 0u;
        return;
    }

    if (reverse > 0.0f && accel == 0.0f) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks / 2, -reverse);
        return;
    }

    if (0.0f > throttle->value && reverse > 0.0f && accel > 0.0f) {
        Ramp_SetTarget(throttle, ext->ramp_ticks_down / 2, 0.0f);
    }
}

/* Drives a kind-10 unit from the player's pad: the throttle ramp, then the steer and pitch inputs.
 * Stick values under 0.01 are dead zone. */
void Player_DriveK10(s32 index, Entity *unit)
{
    Viewport *vp = &g_viewports[index];
    UnitExt *ext = unit->ext.unit;
    RampedValue *throttle = &ext->throttle;
    u32 *braking = (u32 *)((u8 *)ext + 0x2c0);
    f32 reverse = 0.0f;
    f32 accel = 0.0f;
    PadState *pad;
    f32 stick_x;
    f32 stick_y;
    s32 ticks;
    f32 target;

    Player_ReadPedals(vp, &reverse, &accel);

    if (ext->beam_mask != 0u) {
        if ((unit->state_flags & ENTITY_STATE_BONUS_TIME) != 0u) {
            Ramp_SetTarget(throttle, ext->track_ramp_ticks / 4, 1.0f);
            *braking = 0u;
        } else {
            DriveK10_Beams(ext, throttle, braking, reverse, accel);
        }
    } else {
        if (throttle->target != 0.0f) {
            ticks = ext->ramp_ticks_down << 1;
            target = throttle->value * 0.25f;
        } else {
            ticks = ext->track_ramp_ticks / 2;
            target = 0.0f;
        }
        Ramp_SetTarget(throttle, ticks, target);
    }

    pad = vp->pad;
    stick_x = pad->stick_x;
    stick_y = pad->stick_y;

    if (0.01f > abs_f32(stick_x)) {
        ext->steer_input = 0.0f;
    } else if (g_optReverseSteer != 0 && 0.0f > throttle->value && g_gameMode == 0) {
        ext->steer_input = -stick_x;
    } else {
        ext->steer_input = stick_x;
    }

    if (0.01f > abs_f32(stick_y)) {
        ext->pitch_input = 0.0f;
    } else {
        ext->pitch_input = stick_y;
    }
}
