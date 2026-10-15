#include "game.h"

/* Steps a ballistic shot from state->xf.pos for BALLISTIC_TICKS, BALLISTIC_STEP ticks at a time, and writes the
 * position to pos. The velocity is capped at BALLISTIC_MAX_SPEED; drag then changes the acceleration. The position
 * moves by the velocity, then by 8.5 steps of the acceleration; the velocity then gains one step of it. */
void Ballistic_Simulate(Vec3 *pos, BallisticState *state)
{
    Vec3 *velocity = &state->velocity;
    Vec3 *accel = &state->accel;
    Vec3 scaled_accel;
    const f32 step = (f32)BALLISTIC_STEP;
    f32 speed;
    s32 elapsed;

    *pos = state->xf.pos;

    for (elapsed = 0; elapsed < BALLISTIC_TICKS; elapsed += BALLISTIC_STEP) {
        accel->x = state->gravity.x * state->gravity_scale;
        accel->y = state->gravity.y * state->gravity_scale;
        accel->z = state->gravity.z * state->gravity_scale;

        speed = sh4_fsqrt_rm(Vec3_LengthSq(velocity));
        if (speed > BALLISTIC_MAX_SPEED) {
            f32 cap = BALLISTIC_MAX_SPEED / speed;

            velocity->x = velocity->x * cap;
            velocity->y = velocity->y * cap;
            velocity->z = velocity->z * cap;
        }

        if (speed > 0.0f) {
            /* The drag constant is the float one ulp below -0.0006f (the bits the original stores). */
            const f32 drag = -0.0005999999703f;
            f32 drag_x = drag * velocity->x;
            f32 drag_y = drag * velocity->y;
            f32 drag_z = drag * velocity->z;

            accel->x = accel->x + drag_x;
            accel->y = accel->y + drag_y;
            accel->z = accel->z + drag_z;
        }

        scaled_accel.x = accel->x * step;
        scaled_accel.y = accel->y * step;
        scaled_accel.z = accel->z * step;

        {
            f32 move_x = velocity->x * step;
            f32 move_y = velocity->y * step;
            f32 move_z = velocity->z * step;

            pos->x = pos->x + move_x;
            pos->y = pos->y + move_y;
            pos->z = pos->z + move_z;
        }

        {
            f32 kick_x = 8.5f * scaled_accel.x;
            f32 kick_y = 8.5f * scaled_accel.y;
            f32 kick_z = 8.5f * scaled_accel.z;

            pos->x = pos->x + kick_x;
            pos->y = pos->y + kick_y;
            pos->z = pos->z + kick_z;
        }

        velocity->x = velocity->x + scaled_accel.x;
        velocity->y = velocity->y + scaled_accel.y;
        velocity->z = velocity->z + scaled_accel.z;
    }
}
