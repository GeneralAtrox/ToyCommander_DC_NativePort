#include "game.h"

/* Sets up an emitter's position, direction and jitter values, then starts it if it is active.
 * A duration of 0 means the emitter runs forever. */
void Emitter_Init(Emitter *em, u32 flags, s32 duration, const Vec3 *pos, f32 pos_jitter, const Vec3 *dir, f32 dir_jitter, s32 base_a, f32 jitter_a, s32 base_b, f32 jitter_b, s32 base_c, f32 jitter_c, s32 base_d, f32 jitter_d, s32 value_e4, f32 value_e8)
{
    em->flags = flags;
    em->start_time = 0;
    if (duration == 0) {
        em->duration = EMITTER_FOREVER;
        em->time_left = EMITTER_FOREVER;
    } else {
        em->duration = duration;
        em->time_left = duration;
    }

    em->pos.base = *pos;
    em->pos.jitter = pos_jitter;
    em->dir.base = *dir;
    em->dir.jitter = dir_jitter;
    em->a.base = base_a;
    em->a.jitter = jitter_a;
    em->b.base = base_b;
    em->b.jitter = jitter_b;
    em->c.base = base_c;
    em->c.jitter = jitter_c;
    em->d.base = base_d;
    em->d.jitter = jitter_d;
    em->value_e4 = value_e4;
    em->value_e8 = value_e8;
    em->start_pos = *pos;

    if ((em->flags & EMITTER_ACTIVE) == 0) {
        return;
    }

    em->flags |= EMITTER_ACTIVE;
    em->time_left = em->duration;
    Emitter_Start(em, flags, duration, pos);
    em->start_time = g_gameTime;
}
