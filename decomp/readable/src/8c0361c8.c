#include "game.h"

static f32 abs_f32(f32 x)
{
    return x < 0.0f ? -x : x;
}

/* Ramps a unit's throttle toward the speed its track asks for. The ramp is slower when the
 * throttle is moving away from zero. A unit with a controller has its stick inputs cleared instead. */
void Unit_ApplyTrackThrottle(Entity *e)
{
    UnitExt *unit;
    f32 throttle_mag;
    f32 track_mag;
    s32 ticks;

    if ((e->state_flags & ENTITY_STATE_HALTED_A) == 0) {
        return;
    }
    unit = ENTITY_UNIT(e);
    if (unit->meter_shown != 0) {
        if ((e->state_flags & ENTITY_STATE_PLAYER) == 0 && unit->no_rumble == 0) {
            unit->steer_input = 0.0f;
            unit->pitch_input = 0.0f;
        }
        return;
    }

    throttle_mag = abs_f32(unit->throttle.value);
    track_mag = abs_f32(unit->track_throttle);
    if (track_mag > throttle_mag) {
        ticks = unit->track_ramp_ticks;
    } else {
        ticks = unit->ramp_ticks_down;
    }
    Ramp_SetTarget(&unit->throttle, ticks, unit->track_throttle);
}
