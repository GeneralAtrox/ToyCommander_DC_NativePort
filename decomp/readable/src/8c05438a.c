#include "game.h"

/* A random factor 1 + jitter * (r - 0.5), with r = rand() / 32767. The float operations keep the original's order. */
static f32 jitter_factor(f32 jitter)
{
    const f32 inv_rand_max = 3.0518509448e-05f; /* 1 / 32767 */
    f32 scaled = jitter * (f32)rand() * inv_rand_max;

    scaled = scaled - jitter * 0.5f;
    return scaled + 1.0f;
}

static void scale_vec3(Vec3 *dst, const Vec3 *base, f32 factor)
{
    dst->x = base->x * factor;
    dst->y = base->y * factor;
    dst->z = base->z * factor;
}

static void jitter_int(JitterInt *value)
{
    f32 factor;

    if (value->jitter == 0.0f) {
        value->value = value->base;
        return;
    }
    factor = jitter_factor(value->jitter);
    value->value = (s32)sh4_ftrc((f32)value->base * factor);
}

/* Starts an emitter run: each jittered value is picked around its base. flags, duration and pos are not used. */
void Emitter_Start(Emitter *em, u32 flags, s32 duration, const Vec3 *pos)
{
    f32 factor;

    (void)flags;
    (void)duration;
    (void)pos;
    if (em->duration == 0) {
        return;
    }
    em->pos.value = em->start_pos;
    if (em->pos.jitter == 0.0f) {
        em->start_pos = em->pos.base;
    } else {
        factor = jitter_factor(em->pos.jitter);
        scale_vec3(&em->start_pos, &em->pos.base, factor);
    }
    if (em->dir.jitter == 0.0f) {
        em->dir.value = em->dir.base;
    } else {
        factor = jitter_factor(em->dir.jitter);
        scale_vec3(&em->dir.value, &em->dir.base, factor);
    }
    jitter_int(&em->a);
    jitter_int(&em->b);
    jitter_int(&em->c);
    jitter_int(&em->d);
}
