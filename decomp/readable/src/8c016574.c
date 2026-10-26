#include "game.h"

/* Steps a ballistic shot from state->xf.pos for BALLISTIC_TICKS, BALLISTIC_STEP ticks at a time, and writes the
 * position to pos. The velocity is capped at BALLISTIC_MAX_SPEED; drag then changes the acceleration. The position
 * moves by the velocity, then by 8.5 steps of the acceleration; the velocity then gains one step of it. */
void Ballistic_Simulate(Vec3 *pos, BallisticState *state)
{
    Vec3 *velocity = &state->velocity;
    Vec3 *accel = &state->accel;
    Vec3 scaled_accel;
    const f32 step = 16.0f;
    f32 speed;
    s32 elapsed;

    *pos = state->xf.pos;

    for (elapsed = 0; elapsed < BALLISTIC_TICKS; elapsed += BALLISTIC_STEP) {
        Vec3 g = state->gravity;
        f32 gscale = state->gravity_scale;
        Vec3 v;
        Vec3 a;
        Vec3 p;

        g.x = g.x * gscale;
        g.y = g.y * gscale;
        g.z = g.z * gscale;
        accel->z = g.z;
        accel->y = g.y;
        accel->x = g.x;

        speed = sh4_fsqrt_rm(Vec3_LengthSq(velocity));
        if (speed > BALLISTIC_MAX_SPEED) {
            f32 cap = BALLISTIC_MAX_SPEED / speed;

            v = *velocity;
            v.x = v.x * cap;
            v.y = v.y * cap;
            v.z = v.z * cap;
            velocity->z = v.z;
            velocity->y = v.y;
            velocity->x = v.x;
        }

        if (speed > 0.0f) {
            a = *accel;
            v = *velocity;
            a.x = sh4_fmac(-0.00059999997f, v.x, a.x);
            a.y = sh4_fmac(-0.00059999997f, v.y, a.y);
            a.z = sh4_fmac(-0.00059999997f, v.z, a.z);
            accel->z = a.z;
            accel->y = a.y;
            accel->x = a.x;
        }

        a = *accel;
        scaled_accel.x = a.x * step;
        scaled_accel.y = a.y * step;
        scaled_accel.z = a.z * step;

        p = *pos;
        v = *velocity;
        p.x = sh4_fmac(step, v.x, p.x);
        p.y = sh4_fmac(step, v.y, p.y);
        p.z = sh4_fmac(step, v.z, p.z);
        pos->z = p.z;
        pos->y = p.y;
        pos->x = p.x;

        p = *pos;
        p.x = sh4_fmac(8.5f, scaled_accel.x, p.x);
        p.y = sh4_fmac(8.5f, scaled_accel.y, p.y);
        p.z = sh4_fmac(8.5f, scaled_accel.z, p.z);
        pos->z = p.z;
        pos->y = p.y;
        pos->x = p.x;

        v = *velocity;
        v.x = v.x + scaled_accel.x;
        v.y = v.y + scaled_accel.y;
        v.z = v.z + scaled_accel.z;
        velocity->z = v.z;
        velocity->y = v.y;
        velocity->x = v.x;
    }
}
