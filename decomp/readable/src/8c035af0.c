#include "game.h"

/* Aims a unit's steering (and pitch, when with_pitch) at the direction 'to' seen from 'from': the camera angle
 * deltas are scaled from 1/4096 units into the unit's steer_input and pitch_input (-1..1). A unit with a
 * negative track throttle and no meter display gets the direction reversed first. */
void Unit_SteerToward(Entity *e, Vec3 *to, const Vec3 *from, s32 with_pitch)
{
    UnitExt *unit;
    const Vec3 *forward;
    s32 *out_pitch;
    s32 yaw;
    s32 pitch = 0;
    f32 steer_turn;
    f32 pitch_turn;

    unit = e->ext.unit;
    if (((u32)e->desc->kind & 0xau) != 0u) {
        if (unit->meter_shown == 0 && unit->track_throttle < 0.0f) {
            to->x = -to->x;
            to->y = -to->y;
            to->z = -to->z;
        }
    }

    /* The unit's forward vector sits at 0xd8, inside the part of UnitExt S06 leaves unnamed. */
    forward = (const Vec3 *)((u8 *)unit + 0xd8);

    out_pitch = NULL;
    if (with_pitch != 0) {
        out_pitch = &pitch;
    }

    CamAngles_Delta(out_pitch, &yaw, to, forward, from, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    steer_turn = (f32)yaw * (1.0f / 4096.0f);
    unit->steer_input = Math_ClampUnit(steer_turn);

    if (with_pitch != 0) {
        pitch_turn = (f32)pitch * (1.0f / 4096.0f);
        unit->pitch_input = Math_ClampUnit(pitch_turn);
    }
}
