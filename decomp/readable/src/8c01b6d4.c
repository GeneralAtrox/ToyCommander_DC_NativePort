#include "game.h"

/* Stick values inside the dead zone (|v| < 0.01) read as zero. */
static f32 Stick_ApplyDeadZone(f32 v)
{
    if (v > -0.01f && v < 0.01f) {
        return 0.0f;
    }
    return v;
}

/* Pitch from the stick's y axis: dead zone, then inverted when the option is set (not in menus). */
static f32 Player_PitchFromStick(f32 stick_y)
{
    if (stick_y > -0.01f && stick_y < 0.01f) {
        return 0.0f;
    }
    if (g_optInvertYB != 0 && g_gameMode == 0) {
        return -stick_y;
    }
    return stick_y;
}

/* Ramps the throttle toward the pedal input. Bonus time ramps to full speed. */
static void Player_RampThrottle(Entity *unit, f32 reverse, f32 accel)
{
    UnitExt *ext = unit->ext.unit;
    RampedValue *throttle = &ext->throttle;

    if ((unit->state_flags & ENTITY_STATE_BONUS_TIME) != 0u) {
        Ramp_SetTarget(throttle, ext->track_ramp_ticks / 4, 1.0f);
        return;
    }
    if (reverse == 0.0f && accel == 0.0f) {
        Ramp_SetTarget(throttle, ext->ramp_ticks_down, 0.0f);
    } else if (reverse > 0.0f) {
        if (throttle->value > 0.0f || accel != 0.0f) {
            Ramp_SetTarget(throttle, ext->track_ramp_ticks / 2, 0.0f);
        } else {
            Ramp_SetTarget(throttle, ext->track_ramp_ticks / 2, -reverse);
        }
    } else if (accel > 0.0f) {
        if (0.0f > throttle->value) {
            Ramp_SetTarget(throttle, ext->track_ramp_ticks / 2, 0.0f);
        } else {
            Ramp_SetTarget(throttle, ext->track_ramp_ticks, accel);
        }
    }
}

/* Drives a K12 unit from the player's pad: throttle ramp, steer and pitch inputs, and the landing
 * sound and rumble when the wheels touch the ground. */
void Player_DriveK12(s32 index, Entity *unit)
{
    Viewport *vp = &g_viewports[index];
    PadState *pad = vp->pad;
    UnitExt *ext = unit->ext.unit;
    f32 reverse = 0.0f;
    f32 accel = 0.0f;

    Player_ReadPedals(vp, &reverse, &accel);

    if (Unit_AllWheelsOnGround(unit) == 0) {
        /* In the air: the landing flag (0x20000) is cleared. */
        unit->state_flags &= ~0x00020000u;
        ext->pitch_input = Player_PitchFromStick(pad->stick_y);
    } else {
        if ((unit->state_flags & 0x00020000u) == 0u) {
            Unit_PlayActionSound(unit);
            AimNode_SetTarget((AimNode *)((u8 *)ext + 0x2c0), 0x8000, 0u);
            AimNode_SetTarget((AimNode *)((u8 *)ext + 0x2d4), 0x8000, 0u);
            unit->state_flags |= 0x00020000u;
            ext->pitch_input = 0.0f;
            Unit_RumbleTap(unit);
        }
        ext->pitch_input = Player_PitchFromStick(pad->stick_y);
        if (ext->pitch_input > 0.0f) {
            ext->pitch_input = 0.0f;
        }
    }

    Player_RampThrottle(unit, reverse, accel);
    ext->steer_input = Stick_ApplyDeadZone(pad->stick_x);
}
