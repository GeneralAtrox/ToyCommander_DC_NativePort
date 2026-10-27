#include "game.h"

/* A random factor for one colour or offset component: base plus a random share of jitter (scaled by 1 / 32767). */
static f32 random_factor(f32 jitter, f32 base)
{
    return sh4_fmac(1.0f / 32767.0f, jitter * (f32)rand(), base);
}

/* Scales each component of v by its own random factor. */
static void jitter_vec3(Vec3 *v, f32 jitter)
{
    f32 base = 1.0f - jitter * 0.5f;

    v->x = v->x * random_factor(jitter, base);
    v->y = v->y * random_factor(jitter, base);
    v->z = v->z * random_factor(jitter, base);
}

/* Each update either moves the newest segment's ends (while the emitter is still within its interval) or
 * starts a new segment at the head of the emitter's list, in the first free slot of the segment pool. */
void Beam_Update(FxEmitter *beam, const Vec3 *from, const Vec3 *to)
{
    const FxEmitterDesc *desc;
    FxParticle *last;
    FxParticle *pool;
    FxParticle *slot;
    s32 count;
    s32 index;

    if (beam == NULL) {
        return;
    }
    desc = beam->desc;
    if (desc == NULL || (desc->flags & FX_EMITTER_BEAM) == 0) {
        return;
    }
    last = beam->last;
    if (last == NULL) {
        return;
    }

    if (g_gameTime < last->spawn_time + (u32)sh4_ftrc(desc->interval) && beam->state != 1) {
        last->from = *from;
        last->to = *to;
        return;
    }

    pool = (FxParticle *)g_spritePoolB;
    count = g_spritePoolCountB;
    for (index = 0; index < count; index++) {
        slot = &pool[index];
        if (slot->active != 0) {
            continue;
        }

        /* The new segment starts as a copy of the newest one, then is linked in front of it. */
        Shc_BlockCopy((u32)sizeof(FxParticle), slot, last);
        beam->last = slot;
        slot->prev = last;
        if (slot == last) {
            slot->prev = NULL;
        }

        slot->spawn_time = g_gameTime;
        slot->expire_time = g_gameTime + (u32)desc->lifetime;

        slot->color = desc->color;
        if (desc->color_jitter != 0.0f) {
            jitter_vec3(&slot->color, desc->color_jitter);
        }
        slot->vec_4c = desc->vec_50;
        if (desc->vec_50_jitter != 0.0f) {
            jitter_vec3(&slot->vec_4c, desc->vec_50_jitter);
        }

        slot->from = *from;
        slot->to = *to;
        beam->state += 1;
        return;
    }
}
