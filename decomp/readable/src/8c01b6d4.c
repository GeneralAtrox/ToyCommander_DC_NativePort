#include "game.h"

/* Clears the sign bit, so -0.0 becomes +0.0 and NaN keeps its payload (SH-4 fabs). */
static f32 sh4_abs(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* A stick deflection under 0.01 reads as centred. */
static f32 Player_StickValue(f32 stick)
{
    if (0.01f > sh4_abs(stick)) {
        return 0.0f;
    }
    return stick;
}

/* Pitch from the stick y: inverted for the option when playing the main game mode. */
static f32 Player_PitchFromStick(f32 stick_y)
{
    if (0.01f > sh4_abs(stick_y)) {
        return 0.0f;
    }
    if (g_optInvertYB != 0 && g_gameMode == 0) {
        return -stick_y;
    }
    return stick_y;
}

/* Drives a player's K12 unit from the pad: pitch, throttle and steering. */
void Player_DriveK12(s32 index, Entity *unit)
{
    Viewport *vp = &g_viewports[index];
    PadState *pad = vp->pad;
    UnitExt *ext = ENTITY_UNIT(unit);
    f32 reverse = 0.0f;
    f32 accel = 0.0f;
    s32 grounded;
    s32 ramp_ticks = 0;
    f32 ramp_target = 0.0f;
    s32 ramp_wanted = 0;

    Player_ReadPedals(vp, &reverse, &accel);

    grounded = Unit_AllWheelsOnGround(unit);
    if (grounded == 0) {
        unit->state_flags &= ~ENTITY_STATE_HOLD_TILT;
        ext->pitch_input = Player_PitchFromStick(pad->stick_y);
    } else {
        if ((unit->state_flags & ENTITY_STATE_HOLD_TILT) == 0) {
            Unit_PlayActionSound(unit);
            AimNode_SetTarget(UNIT_ROLL_NODE(ext), 0x8000, 0u);
            AimNode_SetTarget(UNIT_TILT_NODE(ext), 0x8000, 0u);
            unit->state_flags |= ENTITY_STATE_HOLD_TILT;
            ext->pitch_input = 0.0f;
            Unit_RumbleTap(unit);
        }
        ext->pitch_input = Player_PitchFromStick(pad->stick_y);
        if (ext->pitch_input > 0.0f) {
            ext->pitch_input = 0.0f;
        }
    }

    if ((unit->state_flags & ENTITY_STATE_BONUS_TIME) != 0) {
        ramp_ticks = ext->track_ramp_ticks;
        if (ramp_ticks < 0) {
            ramp_ticks += 3;
        }
        ramp_ticks >>= 2;
        ramp_target = 1.0f;
        ramp_wanted = 1;
    } else if (reverse == 0.0f && accel == 0.0f) {
        ramp_ticks = ext->ramp_ticks_down;
        ramp_target = 0.0f;
        ramp_wanted = 1;
    } else if (reverse > 0.0f) {
        if (ext->throttle.value > 0.0f || accel != 0.0f) {
            ramp_ticks = ext->track_ramp_ticks;
            if (ramp_ticks < 0) {
                ramp_ticks += 1;
            }
            ramp_ticks >>= 1;
            ramp_target = 0.0f;
        } else {
            ramp_ticks = ext->track_ramp_ticks;
            if (ramp_ticks < 0) {
                ramp_ticks += 1;
            }
            ramp_ticks >>= 1;
            ramp_target = -reverse;
        }
        ramp_wanted = 1;
    } else if (accel > 0.0f) {
        if (0.0f > ext->throttle.value) {
            ramp_ticks = ext->track_ramp_ticks;
            if (ramp_ticks < 0) {
                ramp_ticks += 1;
            }
            ramp_ticks >>= 1;
            ramp_target = 0.0f;
        } else {
            ramp_ticks = ext->track_ramp_ticks;
            ramp_target = accel;
        }
        ramp_wanted = 1;
    }

    if (ramp_wanted != 0) {
        Ramp_SetTarget(&ext->throttle, ramp_ticks, ramp_target);
    }

    ext->steer_input = Player_StickValue(pad->stick_x);
}
