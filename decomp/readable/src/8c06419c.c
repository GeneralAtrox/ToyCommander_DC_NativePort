#include "game.h"

/* An EffectPosFn as the original calls it: the four integer arguments (r4..r7) and four float arguments (fr4..fr7). */
typedef s32 (*PosCallFn)(Transform *out, const void *user, const Transform *origin, const void *user_a,
                         f32 f4, f32 f5, f32 f6, f32 f7);

/* The VecAcc_* accumulator: fr14 = x, fr13 = y, fr12 = z. */
static void vacc_load(Vec3 *acc)
{
    acc->x = sh4_fr(VACC_X);
    acc->y = sh4_fr(VACC_Y);
    acc->z = sh4_fr(VACC_Z);
}

static void vacc_store(const Vec3 *acc)
{
    sh4_set_fr(VACC_Z, acc->z);
    sh4_set_fr(VACC_Y, acc->y);
    sh4_set_fr(VACC_X, acc->x);
}

/* (rand() << 15) | rand(): the first call is the high part. */
static u32 rand30(void)
{
    u32 high = (u32)rand() << 15;
    u32 low = (u32)rand();

    return high | low;
}

/* base plus a random offset of about +-range / 2; no random call when range is 0 */
static u32 random_angle(u32 base, s32 range)
{
    u32 offset;

    if (range == 0) {
        return base;
    }
    offset = (u32)Shc_ModS32(range, (s32)rand30());
    return base + offset - (u32)(range / 2);
}

/* 1 + jitter * (rand / 32767 - 1/2), in the order the original computes it */
static f32 random_factor(f32 jitter)
{
    f32 r = (f32)rand();

    return ((jitter * r) * 3.0518509e-05f - jitter * 0.5f) + 1.0f;
}

/* base + jitter * rand / 32767 (the colour and vector jitter) */
static f32 jitter_term(f32 base, f32 jitter)
{
    f32 r = (f32)rand();

    return sh4_fmac(3.0518509e-05f, jitter * r, base);
}

/* Scales each component of v by its own random factor, x first. */
static void jitter_vec3(Vec3 *v, f32 jitter)
{
    f32 base = 1.0f - jitter * 0.5f;

    v->x = v->x * jitter_term(base, jitter);
    v->y = v->y * jitter_term(base, jitter);
    v->z = v->z * jitter_term(base, jitter);
}

/* base, unless the jitter is at least 0.0099 (then scaled by a random factor) */
static f32 spread_value(f32 base, f32 jitter)
{
    if (0.0099f > jitter) {
        return base;
    }
    return base * random_factor(jitter);
}

/* The lifetime as a tick count; a result of 2^31 or more wraps below zero before the conversion. */
static u32 random_lifetime(s32 lifetime, f32 jitter)
{
    f32 ticks = (f32)lifetime * random_factor(jitter);

    if (!(2147483648.0f > ticks)) {
        ticks = ticks - 4294967296.0f;
    }
    return (u32)sh4_ftrc(ticks);
}

/* The spawn delay of segment number spawned: a lerp over the segment count. */
static u32 lerp_spawn_offset(const FxEmitterDesc *desc, u32 spawned)
{
    u32 delay = *(const u32 *)((const u8 *)desc + 0x0c);
    u32 max_count = *(const u32 *)((const u8 *)desc + 0x08);
    f32 to = (f32)(s32)delay;
    f32 ticks;

    if ((s32)delay < 0) {
        to = to + 4294967296.0f;
    }
    ticks = Math_LerpRatio(0.0f, to, (f32)(s32)max_count, (f32)(s32)spawned);
    return (u32)sh4_ftrc(ticks);
}

/* The first free slot of g_spritePoolA, or NULL. */
static FxEmitter *find_free_emitter(void)
{
    SpriteSlotA *slots = g_spritePoolA;
    s32 count = g_spritePoolCountA;
    s32 i;

    for (i = 0; i < count; i++) {
        if (slots[i].active == 0u) {
            return (FxEmitter *)&slots[i];
        }
    }
    return NULL;
}

/* An emitter with a texture id or model id (ref) that is not set cannot start. */
static int can_start(const FxEmitterDesc *desc)
{
    if ((desc->flags & 0x4u) != 0u) {
        return 1;
    }
    if ((desc->flags & 0x1u) != 0u || (desc->flags & 0x2u) != 0u) {
        return desc->ref != 0u;
    }
    return 1;
}

static void set_tsp_alpha_fix(PvrPolyHeader *header)
{
    header->tsp = (header->tsp & ~0x1c000000u) | 0x04000000u;
}

static void set_tsp_ignore_alpha(PvrPolyHeader *header, u32 flags)
{
    if ((flags & 0x04000000u) != 0u) {
        header->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
    } else {
        header->tsp |= PVR_TSP_IGNORE_TEX_ALPHA;
    }
}

static void set_isp_pcw(PvrPolyHeader *header)
{
    header->isp = (header->isp & ~0x18000000u) | 0x08000000u;
    header->pcw = (header->pcw & ~PVR_PCW_COLTYPE_MASK) | PVR_PCW_COLTYPE_FLOAT;
}

static void init_textured_header(PvrPolyHeader *header, SpriteTexture *texture, u32 flags)
{
    if ((flags & 0x8u) != 0u) {
        PvrHeader_InitTexturedAlphaGouraud(header, texture);
        if ((flags & 0x00040000u) != 0u) {
            set_tsp_alpha_fix(header);
        }
    } else {
        PvrHeader_InitTexturedGouraud(header, texture);
    }
}

static void init_untextured_header(PvrPolyHeader *header, u32 flags)
{
    if ((flags & 0x8u) != 0u) {
        PvrHeader_InitAlphaGouraud(header);
        if ((flags & 0x00040000u) != 0u) {
            set_tsp_alpha_fix(header);
        }
    } else {
        PvrHeader_InitGouraud(header);
    }
}

/* The emitter's PVR header is the 16 bytes at +0x0c. */
static void setup_header(FxEmitter *emitter, const FxEmitterDesc *desc)
{
    PvrPolyHeader *header = (PvrPolyHeader *)((u8 *)emitter + 0x0c);
    SpriteTexture *texture = (SpriteTexture *)(uintptr_t)desc->ref;
    u32 flags = desc->flags;

    if ((flags & 0x4u) != 0u) {
        PvrHeader_Init(header);
        return;
    }
    if ((flags & 0x1u) != 0u) {
        init_textured_header(header, texture, flags);
        set_tsp_ignore_alpha(header, flags);
        set_isp_pcw(header);
        return;
    }
    if ((flags & 0x2u) != 0u || (flags & FX_EMITTER_BEAM) == 0u) {
        return;
    }
    if (texture != NULL) {
        init_textured_header(header, texture, flags);
        set_tsp_ignore_alpha(header, flags);
    } else {
        init_untextured_header(header, flags);
    }
    set_isp_pcw(header);
}

/* A beam segment: from and to are the two points the emitter was given. */
static void beam_segment(FxParticle *particle, const FxEmitterDesc *desc, const FxEmitter *emitter)
{
    const Vec3 *from = *(const Vec3 *const *)((const u8 *)emitter + 0x50);
    const Vec3 *to = (const Vec3 *)(uintptr_t)*(const u32 *)((const u8 *)emitter + 0x54);

    particle->spawn_time = g_gameTime;
    particle->expire_time = particle->spawn_time + (u32)desc->lifetime;
    particle->from = *from;
    particle->to = *to;
}

/* The segment's colour and vector, each copied from the description and jittered. */
static void copy_color_and_vec(FxParticle *particle, const FxEmitterDesc *desc)
{
    particle->color = desc->color;
    if (desc->color_jitter != 0.0f) {
        jitter_vec3(&particle->color, desc->color_jitter);
    }
    particle->vec_4c = desc->vec_50;
    if (desc->vec_50_jitter != 0.0f) {
        jitter_vec3(&particle->vec_4c, desc->vec_50_jitter);
    }
}

/* Sets acc to the emit direction: a speed along (sin, 0, cos) of a random angle. */
static void set_emit_direction(const FxEmitterDesc *desc, Vec3 *acc)
{
    f32 speed = *(const f32 *)((const u8 *)desc + 0x04);
    f32 magnitude;
    f32 sin_value;
    f32 cos_value;

    if (!(speed > 0.0f)) {
        acc->x = 0.0f;
        acc->y = 0.0f;
        acc->z = 0.0f;
        return;
    }
    magnitude = speed;
    if ((desc->flags & 0x10000000u) != 0u) {
        magnitude = (speed * (f32)rand()) * 3.0518509e-05f;
    }
    sh4_fsca((u32)Shc_ModS32(0xffff, (s32)rand30()), &sin_value, &cos_value);
    acc->x = magnitude * cos_value;
    acc->y = 0.0f;
    acc->z = magnitude * sin_value;
}

/* A non-beam segment: its direction, width, spread, angles, timing and interval. */
static void non_beam_segment(FxParticle *particle, const FxEmitterDesc *desc, const FxEmitter *emitter,
                             u32 spawned, u32 mode, Vec3 *acc)
{
    Vec3 *spread_dir = (Vec3 *)((u8 *)particle + 0x30);
    f32 *width = (f32 *)((u8 *)particle + 0x28);
    u32 *seed = (u32 *)((u8 *)particle + 0x2c);
    f32 *interval = (f32 *)((u8 *)particle + 0x3c);
    f32 spread;
    f32 sin1;
    f32 cos1;
    f32 sin2;
    f32 cos2;
    u32 angle;

    set_emit_direction(desc, acc);
    if ((mode & 0x6u) == 0u) {
        const Transform *xf = (const Transform *)((const u8 *)emitter + 0x20);

        particle->to = xf->pos;
        vacc_store(acc);
        Xmtrx_LoadMat3(&xf->rot);
        vacc_load(acc);
        VecAcc_TransformDir();
        vacc_load(acc);
    }
    vacc_store(acc);
    VecAcc_Store(&particle->from);
    vacc_load(acc);

    spread = spread_value(*(const f32 *)((const u8 *)desc + 0x30), *(const f32 *)((const u8 *)desc + 0x34));
    *width = spread_value(*(const f32 *)((const u8 *)desc + 0x28), *(const f32 *)((const u8 *)desc + 0x2c));
    if (spread == 0.0f && *width == 0.0f) {
        particle->active |= 0x8u;
    }

    angle = random_angle(*(const u32 *)((const u8 *)desc + 0x18), *(const s32 *)((const u8 *)desc + 0x1c));
    sh4_fsca(angle, &sin1, &cos1);
    cos1 = cos1 * spread;
    spread_dir->y = sin1 * spread;

    angle = random_angle(*(const u32 *)((const u8 *)desc + 0x20), *(const s32 *)((const u8 *)desc + 0x24));
    sh4_fsca(angle, &sin2, &cos2);
    spread_dir->x = sin2 * cos1;
    spread_dir->z = cos2 * cos1;

    particle->spawn_time = g_gameTime;
    if (*(const u32 *)((const u8 *)desc + 0x0c) != 0u) {
        if ((desc->flags & 0x02000000u) != 0u) {
            particle->spawn_time = particle->spawn_time
                + Shc_ModU32(*(const u32 *)((const u8 *)desc + 0x0c), rand30());
        } else {
            particle->spawn_time = particle->spawn_time + lerp_spawn_offset(desc, spawned);
        }
    }

    if (*(const f32 *)((const u8 *)desc + 0x14) == 0.0f) {
        particle->expire_time = particle->spawn_time + (u32)desc->lifetime;
    } else {
        particle->expire_time = particle->spawn_time
            + random_lifetime(desc->lifetime, *(const f32 *)((const u8 *)desc + 0x14));
    }

    copy_color_and_vec(particle, desc);

    if ((desc->flags & 0x80u) != 0u) {
        f32 interval_jitter = *(const f32 *)((const u8 *)desc + 0x6c);

        if (interval_jitter > 0.0099f) {
            *interval = desc->interval * random_factor(interval_jitter);
        } else {
            *interval = desc->interval;
        }
        if (*interval > 0.0f) {
            particle->active |= 0x10u;
            if ((desc->flags & 0x100000u) != 0u) {
                if ((s32)Shc_ModS32(100, (s32)rand()) >= 50) {
                    particle->active |= 0x20u;
                }
            } else if ((desc->flags & 0x80000u) != 0u) {
                particle->active |= 0x20u;
            }
        }
    }

    if ((desc->flags & 0x01000000u) != 0u) {
        *seed = (u32)Shc_ModS32(0xffff, (s32)rand30());
    }
}

FxEmitter *Effect_SpawnEmitter(const FxEmitterDesc *desc, u32 unused_r5, const Transform *origin, const void *user_a, u32 user_b, u32 user_c, EffectPosFn pos_fn)
{
    Vec3 acc;
    FxEmitter *emitter;
    FxParticle *particles;
    FxParticle *prev = NULL;
    s32 particle_count;
    s32 i;
    u32 max_count;
    u32 spawned = 0u;
    u32 mode = 1u;
    u32 flags;
    int is_beam;

    (void)unused_r5;
    vacc_load(&acc);
    if (desc == NULL) {
        return NULL;
    }
    emitter = find_free_emitter();
    if (emitter == NULL || !can_start(desc)) {
        vacc_store(&acc);
        return NULL;
    }
    flags = desc->flags;
    is_beam = (flags & FX_EMITTER_BEAM) != 0u;

    setup_header(emitter, desc);
    *(u32 *)((u8 *)emitter + 0x08) = g_gameTime;
    emitter->desc = desc;
    *(Transform *)((u8 *)emitter + 0x20) = *origin;
    *(const void **)((u8 *)emitter + 0x50) = user_a;
    *(u32 *)((u8 *)emitter + 0x54) = user_b;
    *(u32 *)((u8 *)emitter + 0x58) = user_c;
    *(EffectPosFn *)((u8 *)emitter + 0x5c) = pos_fn;

    if (pos_fn != NULL) {
        if ((flags & 0x00400000u) != 0u) {
            mode = 3u;
        } else if ((flags & 0x00800000u) != 0u) {
            mode = 5u;
        } else {
            /* the callee also reads the origin (r6), user_a (r7) and fr4..fr7 (zero here) */
            ((PosCallFn)pos_fn)((Transform *)((u8 *)emitter + 0x20), (const void *)((u8 *)emitter + 0x50),
                                origin, user_a, 0.0f, 0.0f, 0.0f, 0.0f);
            *(EffectPosFn *)((u8 *)emitter + 0x5c) = NULL;
        }
    }
    if ((flags & 0x40000000u) != 0u) {
        mode |= 0x40u;
    }

    max_count = *(const u32 *)((const u8 *)desc + 0x08);
    particles = (FxParticle *)g_spritePoolB;
    particle_count = g_spritePoolCountB;
    for (i = 0; i < particle_count; i++) {
        FxParticle *particle = particles + i;
        u32 segment_mode = mode;

        if (particle->active != 0u) {
            continue;
        }
        if (spawned == 0u) {
            emitter->last = particle;
        } else {
            prev->prev = particle;
        }
        copy_color_and_vec(particle, desc);
        if (is_beam) {
            beam_segment(particle, desc, emitter);
            segment_mode = mode | 0x8u;
        } else {
            non_beam_segment(particle, desc, emitter, spawned, mode, &acc);
        }
        particle->active |= segment_mode;
        spawned++;
        prev = particle;
        if (spawned == max_count) {
            break;
        }
    }
    if (spawned > 0u) {
        prev->prev = NULL;
    }
    emitter->state = (s32)spawned;

    vacc_store(&acc);
    if (is_beam && (flags & 0x7u) == 0u) {
        return emitter;
    }
    return NULL;
}
