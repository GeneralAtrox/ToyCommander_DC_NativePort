/* S10 (part 2, included by s10.h): effect and sound descriptions, effect emitters and beam segments (overlays
 * of S18's sprite slots), sound voices, and the world zones (gravity, flow, teleport, material, fog). */
#ifndef S10_FX_H
#define S10_FX_H

/* ---- Effects ----
 * An effect id names an EffectDef (World_GetEffectDef): a list of parts, each started by S18's fn_8c06419c
 * (Effect_Spawn). Ids count from 1; s20.h's RES_SHARED_ID bit selects the shared world's table. */

#define EFFECT_TELEPORT 0x40000001u  /* played where a teleport zone sends a body */

/* Effect_Spawn returns the last emitter started (NULL = none). Its unused_r5 is passed on and never read:
 * callers pass 0, Entity_SpawnEffectAtPoint passes the body's model pointer (RigidBody.model).
 * Where an effect follows: called with the effect's user words (user_a, user_b of Effect_Spawn). */
typedef s32 (*EffectPosFn)(Transform *out, const void *user);

/* The position callback of an effect on a rigid-body point (Effect_GetBodyPointTransform). */
#define EFFECT_POS_BODY_POINT ((EffectPosFn)0x8c011502u)

/* User words of Effect_GetBodyPointTransform: Effect_Spawn's user_a and user_b. */
typedef struct EffectBodyPoint {
    const struct RigidBody *body; /* 0x00 */
    s32 point;               /* 0x04: index into the body's point transforms; < 0 = the body itself */
} EffectBodyPoint;

/* User words of Effect_GetProjectilePointTransform (Projectiles_Update): the effect stops following (the
 * callback returns 0) once the projectile's seq differs, i.e. the pool slot was reused. */
typedef struct EffectProjectilePoint {
    const struct Projectile *projectile; /* 0x00 */
    s32 point;               /* 0x04: index into the projectile's point transforms */
    u32 seq;                 /* 0x08: Projectile.seq when the effect started */
} EffectProjectilePoint;

/* FxEmitterDesc.flags */
#define FX_EMITTER_BEAM 0x20000000u  /* segments are spawned between two moving points (Beam_Update) */

/* The description of one emitter (S18 reads the rest). */
typedef struct FxEmitterDesc {
    u32 flags;               /* 0x00: FX_EMITTER_* */
    u8 unknown_04[0xc];
    s32 lifetime;            /* 0x10: ticks a segment lives */
    u8 unknown_14[0x2c];
    Vec3 color;              /* 0x40 */
    f32 color_jitter;        /* 0x4c: 0 = none */
    Vec3 vec_50;             /* 0x50 */
    f32 vec_50_jitter;       /* 0x5c: 0 = none */
    u8 unknown_60[0x8];
    f32 interval;            /* 0x68: ticks between two segments */
    u32 unknown_6c;
    u32 ref;                 /* 0x70: texture id (EffectPart types 1, 5) or model id (type 2) until Effect_ResolveRefs
                              * makes it a pointer (EFFECT_PART_REF, s02.h) */
    u8 unknown_74[0x18];
} FxEmitterDesc; /* 0x8c bytes */

#define EFFECT_PART_TYPE_MIN 1  /* EffectPart.type: 1, 2, 4 or 5; anything else ends the list */

typedef struct EffectPart {
    u32 type;                /* 0x00 */
    FxEmitterDesc desc;      /* 0x04 */
} EffectPart; /* 0x90 bytes */

typedef struct EffectDef {
    s32 count;               /* 0x00 */
    EffectPart parts[1];     /* 0x04: count parts */
} EffectDef;

/* A running emitter: an S18 SpriteSlotA (g_spritePoolA). */
typedef struct FxEmitter {
    s32 state;               /* 0x00: SpriteSlotA.active; 1 = Beam_Update starts a new segment every time */
    struct FxParticle *last; /* 0x04: newest segment; NULL = none */
    u8 unknown_08[0x14];
    const FxEmitterDesc *desc; /* 0x1c */
    u8 unknown_20[0x40];
} FxEmitter; /* 0x60 bytes */

/* A beam segment: an S18 SpriteSlotB (g_spritePoolB, g_spritePoolCountB slots). */
typedef struct FxParticle {
    u32 active;              /* 0x00: SpriteSlotB.active; 0 = free */
    struct FxParticle *prev; /* 0x04: older segment of the same beam; NULL = first */
    Vec3 from;               /* 0x08 */
    Vec3 to;                 /* 0x14 */
    u32 spawn_time;          /* 0x20: g_gameTime */
    u32 expire_time;         /* 0x24: spawn_time + desc->lifetime */
    u8 unknown_28[0x18];
    Vec3 color;              /* 0x40: desc color, jittered */
    Vec3 vec_4c;             /* 0x4c: desc vec_50, jittered */
    u32 unknown_58;
} FxParticle; /* 0x5c bytes */

/* ---- Sounds ----
 * A sound id names a SoundDef (World_GetSoundDef; ids count from 1, RES_SHARED_ID selects the shared
 * world's table). Sound_Play takes a free voice of g_soundVoices and returns its handle (0 = not played). */

#define SOUND_UNIT_IMPACT 0x40000001u /* Contact_PlayImpactSound, for a unit with meter_shown > 0 */
#define SOUND_TELEPORT 0x40000005u   /* a body enters a teleport zone */
#define SOUND_VALUE_SET 0x40000007u  /* Game_SetValue index 4 changes, Entity_SetValue150 becomes set */

/* A sound's position source (callback arg = Sound_Play's cb_arg): fills pos and vel, and optionally the
 * pitch (when want_pitch), whether the sound is placed (*positional) and its gain. Each callback reads only
 * the parameters it needs (Sound_PosVehicle and Sound_PosUnit use all seven; Sound_PosLocator only gain). */
typedef s32 (*SoundPosFn)(void *arg, Vec3 *pos, Vec3 *vel, f32 *intensity, s32 *positional, s32 want_intensity,
                          f32 *gain);

/* Position callbacks, as addresses (Sound_PosProjectile, Sound_PosEntity, Sound_PosUnit, Sound_PosLocator). */
#define SOUND_POS_PROJECTILE ((SoundPosFn)0x8c042060u)  /* arg: a Projectile */
#define SOUND_POS_ENTITY ((SoundPosFn)0x8c041fdcu)      /* arg: an Entity (Entity_PlaySoundFollow) */
#define SOUND_POS_UNIT ((SoundPosFn)0x8c0421bau)        /* arg: an Entity (engine sound) */
#define SOUND_POS_LOCATOR ((SoundPosFn)0x8c0422a4u)     /* arg: none (Locator_PlaySoundFollow) */

/* SoundPart.flags bits read by Sound_Play */
#define SOUND_PART_LOOP 0x01u /* use point_count envelope points (else points[0]); S23's SOUND_PART_ENVELOPE.
                               * Looping is oneshot (unknown_02) == 0 */

/* One part of a sound (SoundDef_Load, S23; s23.h's SOUND_PART_* macros view the same words). */
typedef struct SoundPart {
    u8 flags;                /* 0x00: SOUND_PART_* */
    u8 unknown_01;
    u8 unknown_02;           /* 0x02: oneshot: 1 = play once, 0 = loop (the voice is busy) */
    u8 point_count;          /* 0x03: envelope points used with SOUND_PART_LOOP */
    LibSoundSample *sample;  /* 0x04: an index into the file's name list until SoundDef_Load resolves it */
    f32 pitch;               /* 0x08: semitones */
    u8 unknown_0c[0xc];
    f32 pitch_min;           /* 0x18: SoundPart_RandomizePitch: pitch = min + rand() / 32767 * range */
    f32 pitch_range;         /* 0x1c */
    s32 volume;              /* 0x20: SoundDef_ScaleVolumes multiplies the point volumes by it */
    f32 near_dist;           /* 0x24: SoundPart_DistanceGain (near and far are Windows macros) */
    f32 far_dist;            /* 0x28 */
    SoundEnvPoint points[8]; /* 0x2c: s23.h */
} SoundPart; /* 0x8c bytes */

typedef struct SoundDef {
    s32 count;               /* 0x00: parts */
    u32 unknown_04;
    const SoundPart *parts;  /* 0x08 */
} SoundDef;

#define SOUND_VOICE_COUNT 128
#define SOUND_VOICE_PARTS_MAX 8 /* handles[] room (assumed: the voice is 156 bytes) */

/* A playing sound (S23 updates and stops voices; fn_8c04b266 picks a free one). */
typedef struct SoundVoice {
    u32 age;                 /* 0x00: start time: g_gameTime of the first update; 0 = not updated yet */
    u32 handle;              /* 0x04: g_soundHandleSeq when started */
    u16 state;               /* 0x08: 0 = free, 1 = started */
    u16 busy;                /* 0x0a: 1 = a part loops or is busy: never taken for another sound */
    f32 intensity;           /* 0x0c: Sound_Play's fr4 argument (0, an impact strength or a random 0..1) */
    u32 has_pos;             /* 0x10: pos is set */
    f32 dist[4];             /* 0x14: distance to each listener */
    u32 unknown_24;          /* 0x24..0x2f: Vec3 velocity from the position callback; cleared when started */
    u32 unknown_28;
    u32 unknown_2c;
    Vec3 pos;                /* 0x30 */
    Vec3 view_pos[4];        /* 0x3c: the position seen by each listener */
    void *cb_arg;            /* 0x6c */
    SoundPosFn pos_fn;       /* 0x70: NULL = fixed position */
    s32 part_count;          /* 0x74: SoundDef.count */
    const SoundPart *parts;  /* 0x78 */
    s32 handles[SOUND_VOICE_PARTS_MAX]; /* 0x7c: -1 = not started */
} SoundVoice; /* 156 bytes */

/* ---- World zones ----
 * A zone is a GridObject's data (GridObject word 0x60) linked into the spatial grid with link type
 * GRID_LINK_ZONE. Its shapes are relative to origin; Zone_ContainsPoint tests them. */

#define GRID_LINK_ZONE 7         /* GridLink.type: GridLink.entity is a (GridObject *) */
#define ZONE_OF(obj) (*(Zone **)((u8 *)(obj) + 0x60))  /* obj: a GridObject */

#define ZONE_KIND_GRAVITY_PUSH 4 /* entity gravity = data.accel; restored on leaving */
#define ZONE_KIND_GRAVITY_SET 5  /* entity gravity = data.accel (kept) */
#define ZONE_KIND_FLOW_DEPTH 6   /* flow, scaled by the depth (S08's Zone_GetFlowDepth) */
#define ZONE_KIND_TELEPORT 7     /* body transform = data.teleport */
#define ZONE_KIND_FLOW 8         /* flow at depth 1 */
#define ZONE_KIND_MATERIAL 9     /* projectiles play the weapon's zone effect (WeaponDef_GetZoneFx) */
#define ZONE_KIND_FLOW_FLAT 10   /* flow, depth measured at (center.x, body y, center.z) */
#define ZONE_KIND_FOG 11         /* Viewport_UpdateFogZone: Fog_Select(data.fog.index, &data.fog.color) */
#define ZONE_KIND_FIRST_ACTIVE 4 /* zones of a lower kind are ignored */

/* An acceleration: direction and scale (EntityExtBase.accel_dir / accel_scale have this layout). */
typedef struct ZoneAccel {
    Vec3 dir;                /* 0x00 */
    f32 scale;               /* 0x0c */
} ZoneAccel; /* 0x10 bytes */

/* A flow pushing an entity (written to the entity's ext, ENTITY_EXT_FLOW). */
typedef struct ZoneFlow {
    Vec3 dir;                /* 0x00 */
    f32 speed;               /* 0x0c */
    f32 depth;               /* 0x10: > 0 */
} ZoneFlow; /* 0x14 bytes */

typedef struct Zone {
    s32 id;                  /* 0x00: > 0 */
    s32 kind;                /* 0x04: ZONE_KIND_* */
    u32 unknown_08;          /* 0x08: the record size */
    Vec3 origin;             /* 0x0c */
    union {
        Transform teleport;  /* ZONE_KIND_TELEPORT */
        ZoneAccel accel;     /* ZONE_KIND_GRAVITY_* */
        struct {
            Vec3 dir;        /* 0x18 */
            f32 speed;       /* 0x24 */
            Vec3 center;     /* 0x28: ZONE_KIND_FLOW_FLAT */
        } flow;              /* ZONE_KIND_FLOW* */
        s32 material;        /* ZONE_KIND_MATERIAL: matched against WeaponZoneFx.material */
        struct {
            s32 index;       /* 0x18 */
            ColorRgbF color; /* 0x1c */
        } fog;               /* ZONE_KIND_FOG */
    } data;                  /* 0x18 */
    s32 shape_count;         /* 0x48 */
    u8 shapes[4];            /* 0x4c: shape_count variable-size BodyShapes stored inline (ZONE_SHAPES; S08's
                              * Shape_Next steps to the next, Shape_ContainsPoint tests one) */
} Zone;

/* The first of a zone's inline shapes (BodyShape is S29's, s29.h). */
#define ZONE_SHAPES(z) ((const struct BodyShape *)(const void *)(z)->shapes)

#endif
