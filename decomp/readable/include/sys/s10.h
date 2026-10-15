/* S10: weapons. Projectiles (missiles, ballistic shells, mines) and tracers (hit-scan shots) in the world
 * pools, the weapon description getters, unit weapon effects (guns, launchers, beams, engine), effect and
 * sound lookups and playback, the world zones, and the script ops that fire weapons and play effects.
 * s29.h and s28.h only depend on earlier headers (s15.h includes s29.h already). Fields other systems have
 * not declared yet are read with the macros below (see requests/S10.md). */
#ifndef S10_H
#define S10_H

#include "s29.h"
#include "s28.h"
#include "s10_fx.h"

/* ---- Weapon descriptions (S15's WeaponDef) ----
 * Every table is indexed by level - 1 (level WEAPON_LEVEL_MIN..WEAPON_LEVEL_MAX) and is valid only when its
 * WeaponDef.flags bit is set; the getters return 0 (or NULL) otherwise. WeaponDef (s15.h) has the full
 * layout; WeaponSpec and WEAPON_SPEC(def) are kept as aliases. */

#define WEAPON_KIND_TRACER 1     /* hit-scan: Tracer_Spawn */
#define WEAPON_KIND_MISSILE 2    /* homing when given a target */
#define WEAPON_KIND_BALLISTIC 3  /* falls under gravity */
#define WEAPON_KIND_MINE 4       /* placed by S12's fn_8c016c1c */

/* WeaponDef.flags (s15.h has the icon bits) */
#define WEAPON_DEF_KIND 0x00000001u
#define WEAPON_DEF_MESH 0x00000002u
#define WEAPON_DEF_LAUNCH_FX 0x00000004u
#define WEAPON_DEF_TRAIL 0x00000008u
#define WEAPON_DEF_IMPACT_FX 0x00000010u
#define WEAPON_DEF_DAMAGE 0x00000020u
#define WEAPON_DEF_LIFETIME 0x00000040u
#define WEAPON_DEF_LAUNCH_SOUND 0x00000080u
#define WEAPON_DEF_LOOP_SOUND 0x00000100u
#define WEAPON_DEF_IMPACT_SOUND 0x00000200u
#define WEAPON_DEF_RANGE 0x00002000u
#define WEAPON_DEF_LAUNCH 0x00010000u
#define WEAPON_DEF_HIT_SOUND 0x00040000u
#define WEAPON_DEF_EXPIRE_SOUND 0x00080000u
#define WEAPON_DEF_EXPIRE_FX 0x00100000u
#define WEAPON_DEF_BEAM 0x00200000u

#define WEAPON_RANGE_DEFAULT 1000000000.0f /* WeaponDef_GetRange without a range table (literal) */

/* A smoke trail: effect every interval ticks at a point. */
typedef struct WeaponTrail {
    s32 effect;              /* 0x00: effect id */
    s32 point;               /* 0x04 */
    s32 interval;            /* 0x08: ticks */
} WeaponTrail; /* 0xc bytes */

/* Damage at impact. Same layout as S28's ExplosionDesc (unknown_00 there is damage). */
typedef struct WeaponDamage {
    s32 damage;              /* 0x00: subtracted from UnitExt.health */
    f32 radius;              /* 0x04: > 0: Explosion_ApplyDesc at the impact */
} WeaponDamage; /* 8 bytes */

typedef struct WeaponLaunch {
    f32 speed;               /* 0x00: velocity = xform.rot * (0, 0, speed) */
    f32 mass;                /* 0x04: RigidDynamics.mass */
} WeaponLaunch; /* 8 bytes */

/* A beam between two points of the projectile (or unit). */
typedef struct WeaponBeam {
    s32 point_a;             /* 0x00 */
    s32 point_b;             /* 0x04 */
    s32 effect;              /* 0x08: effect id */
} WeaponBeam; /* 0xc bytes */

/* What a projectile plays in a material zone (ZONE_KIND_MATERIAL), per level. */
typedef struct WeaponZoneLevel {
    s32 effect;              /* 0x00: effect id */
    s32 sound;               /* 0x04: sound id */
} WeaponZoneLevel;

typedef struct WeaponZoneFx {
    s32 material;            /* 0x00: Zone data.material */
    WeaponZoneLevel levels[3]; /* 0x04: [level - 1] (WeaponDef_GetZoneFx returns one) */
} WeaponZoneFx; /* 0x1c bytes */

/* WeaponSpec was S10's full view of WeaponDef; S15 has merged it (s15.h). Kept as an alias. */
typedef WeaponDef WeaponSpec;

#define WEAPON_SPEC(def) ((const WeaponSpec *)(def))

/* GameWorld word 0x18c (S29 has not declared it yet): weapon descriptions by id, defs[id - 1]. */
#define WORLD_WEAPON_DEFS(w) (*(WeaponDef ***)((u8 *)(w) + 0x18c))
/* GameWorld words 0x1e0 and 0x1e4: effect and sound descriptions by id - 1 (World_GetEffectDef/SoundDef). */
#define WORLD_EFFECT_DEFS(w) (*(const EffectDef ***)((u8 *)(w) + 0x1e0))
#define WORLD_SOUND_DEFS(w) (*(const SoundDef ***)((u8 *)(w) + 0x1e4))

/* ---- Projectiles (WorldMemory.pool_a items) ----
 * The head is laid out like a RigidBody (PROJECTILE_BODY passes it to the body functions). */

#define PROJECTILE_ACTIVE 0x0001u        /* 0 = free */
#define PROJECTILE_LIFETIME 0x0002u      /* expires at expire_time; Projectile_Draw lights it only when clear */
#define PROJECTILE_FLAG_04 0x0004u       /* set at spawn */
#define PROJECTILE_PENDING 0x0008u       /* spawned; Projectile_Launch not done yet (not drawn) */
#define PROJECTILE_TRAIL 0x0010u         /* trail effect every WeaponTrail.interval */
#define PROJECTILE_DYNAMICS 0x0020u      /* moved by RigidDynamics_Integrate */
#define PROJECTILE_MISSILE 0x0040u       /* kind 2; with a beam: node anims spin */
#define PROJECTILE_ORIENT 0x0080u        /* kind 3: turned to face its velocity */
#define PROJECTILE_MINE 0x0100u          /* counted in WorldMemory.pool_a_extra; drawn bobbing along gravity */
#define PROJECTILE_LAUNCH_SOUND 0x0200u  /* play the launch sound at launch */
#define PROJECTILE_HOMING 0x0400u        /* turns toward target while lock_player locks it */
#define PROJECTILE_BEAM 0x0800u          /* has a beam emitter */
#define PROJECTILE_SPIN 0x1000u          /* node_anims[1].spin turns each frame */
#define PROJECTILE_SPAWN_FLAGS 0x000du   /* ACTIVE | FLAG_04 | PENDING */

#define PROJECTILE_NODE_OFFSET_ADDED 0x1u /* Projectile.node_flags: the mesh offset was added to xform.pos */
#define PROJECTILE_NODE_FLAGS 2u         /* node_flags at launch */
#define GRID_LINK_PROJECTILE 5           /* GRID_NODE_TYPE of a projectile's grid node */
#define PROJECTILE_NODE_ANIMS 3          /* parts MeshNode_Update animates */
#define PROJECTILE_SPIN_RATE 40          /* spin += g_frameTicks * this */

/* Pre-step hook of a ballistic projectile (a code address with no function entry). */
#define PROJECTILE_BALLISTIC_STEP ((RigidStepFn)0x8c034758u)

/* One animated part (MeshNode_Update reads PROJECTILE_NODE_ANIMS of them). */
typedef struct ProjectileNodeAnim {
    u8 unknown_00[0x10];
    s16 spin;                /* 0x10: angle */
    u8 unknown_12[0x2];
    f32 scale;               /* 0x14: 1.0 */
} ProjectileNodeAnim; /* 0x18 bytes */

typedef struct Projectile {
    Transform xform;         /* 0x000 */
    u32 node_flags;          /* 0x030: PROJECTILE_NODE_* */
    Mesh *mesh;              /* 0x034: World_GetMesh(WeaponDef_GetMeshId); its word 0x40 counts points */
    u8 unknown_038[0x4];
    u32 unknown_03c;         /* cleared when freed */
    u8 unknown_040[0x4];
    Transform *points;       /* 0x044: as RigidBody (BODY_POINTS) */
    u8 unknown_048[0xc];
    RigidDynamics dyn;       /* 0x054: dyn.unknown_88 = the projectile (ballistic) */
    Vec3 gravity;            /* 0x0e8: g_defaultGravity, or the owner's accel_dir (mines) */
    u32 unknown_0f4;         /* 0x0f4: draw stamp (the frame it was last drawn) */
    GridNode grid;           /* 0x0f8: GRID_LINK_PROJECTILE, owner = the projectile, xf = &xform */
    u8 unknown_154[0x60];
    u32 flags;               /* 0x1b4: PROJECTILE_* */
    u32 seq;                 /* 0x1b8: g_projectileSeq at spawn (the lowest is the oldest) */
    Entity *owner;    /* 0x1bc */
    Entity *target;   /* 0x1c0: homing target */
    Player *lock_player; /* 0x1c4: the owner's player; homing lasts while VIEWPORT_LOCK == target */
    s32 zone_id;             /* 0x1c8: material zone it is in; -1 = none */
    ProjectileNodeAnim *node_anims; /* 0x1cc: &anims[0] when spinning, else NULL */
    ProjectileNodeAnim anims[3]; /* 0x1d0 */
    const WeaponDef *def;    /* 0x218 */
    s32 level;               /* 0x21c: 1..WEAPON_LEVEL_MAX */
    s32 point;               /* 0x220: owner body point it is launched from */
    u32 launch_time;         /* 0x224: g_gameTime */
    u32 expire_time;         /* 0x228 */
    u32 next_trail_time;     /* 0x22c */
    Vec3 prev_pos;           /* 0x230: xform.pos before this frame's move */
    FxEmitter *beam;         /* 0x23c */
    s32 loop_sound;          /* 0x240: sound handle; 0 = none */
    struct Projectile *next; /* 0x244: next in-use projectile */
} Projectile; /* 0x248 bytes */

#define PROJECTILE_BODY(p) ((RigidBody *)(p))
#define PROJECTILE_POOL(w) (&WORLD_MEMORY(w)->pool_a)    /* items are Projectiles */
#define PROJECTILE_MINE_COUNT(w) (WORLD_MEMORY(w)->pool_a_extra)

/* State of Ballistic_Simulate (Weapon_PredictImpact fills it). */
typedef struct BallisticState {
    Transform xf;            /* 0x00: start; xf.pos is copied to the output first */
    Vec3 gravity;            /* 0x30 */
    Vec3 accel;              /* 0x3c: gravity * gravity_scale, each step */
    Vec3 velocity;           /* 0x48: speed clamped to BALLISTIC_MAX_SPEED */
    f32 gravity_scale;       /* 0x54 */
} BallisticState; /* 0x58 bytes */

#define BALLISTIC_TICKS 500      /* simulated time */
#define BALLISTIC_STEP 16        /* ticks per step */
#define BALLISTIC_MAX_SPEED 2.0f
#define BALLISTIC_DRAG -0.0006f

/* ---- Tracers (WorldMemory.pool_c items): a hit-scan shot drawn for one frame ---- */

#define TRACER_PENDING 0x1u      /* spawned: Tracers_Update fires it */
#define TRACER_FIRED 0x2u        /* fired; drawn this frame */
#define TRACER_DRAWN 0x4u        /* set after drawing: freed by the next Tracers_Update */

typedef struct Tracer {
    u32 flags;               /* 0x00: TRACER_*; 0 = free */
    Entity *owner;    /* 0x04 */
    s32 point;               /* 0x08: owner body point */
    const WeaponDef *def;    /* 0x0c */
    s32 level;               /* 0x10 */
    Transform xform;         /* 0x14: the muzzle; the shot goes along the rot column 2 */
    Vec3 start;              /* 0x44 */
    Vec3 end;                /* 0x50 */
    struct Tracer *next;     /* 0x5c: next in-use tracer */
} Tracer; /* 0x60 bytes */

#define TRACER_POOL(w) (&WORLD_MEMORY(w)->pool_c)       /* items are Tracers */

/* A tracer's ray query (GridQuery plus the projectile hit). */
typedef struct TracerQuery {
    Tracer *tracer;          /* 0x00 */
    Vec3 origin;             /* 0x04 */
    Vec3 dir;                /* 0x10 */
    f32 max_dist;            /* 0x1c: WeaponDef_GetRange */
    f32 hit_dist;            /* 0x20 */
    Vec3 hit_pos;            /* 0x24 */
    Entity *hit_entity; /* 0x30 */
    Projectile *hit_projectile; /* 0x34 */
} TracerQuery; /* 0x38 bytes */

/* Ray walk cell callbacks for Grid_WalkRayCells, as addresses. */
#define GRID_CELL_TRACER ((GridCellFn)0x8c017f18u)  /* Tracer_TestCell; query: a TracerQuery, cast to GridQuery * */
#define GRID_CELL_SIGHT ((GridCellFn)0x8c021cbau)   /* query: a GridQuery (Entity_HasLineOfSight) */

/* ---- Unit weapon effects ----
 * UNIT_FX_DEF and UNIT_FX give S15's UnitDef (UNIT_DEF) and UnitSlots (UNIT_SLOTS), under S10's old names. */

#define UNIT_DEF_ENGINE_FX 0x00010000u   /* UnitDef.flags: engine sound and effect */
#define UNIT_DEF_COPY_VALUES 0x00040000u /* UnitDef.flags: treads (s04.h UNIT_DEF_TREADS): Unit_CopyDefValues copies
                                         * UnitSlots.tread_uv to g_unitDefValues for the tread draw */
#define UNIT_BEAM_EFFECTS 5              /* UnitBeam.effects: [0] player unit, [1 + team or colour] */

/* A gun or launcher firing every period calls when calls % period == phase. */
typedef struct UnitGun {
    s32 point;               /* 0x00: body point */
    s32 period;              /* 0x04 */
    s32 phase;               /* 0x08 */
} UnitGun; /* 0xc bytes */

typedef struct UnitBeam {
    s32 point_a;             /* 0x00 */
    s32 point_b;             /* 0x04 */
    s32 effects[UNIT_BEAM_EFFECTS]; /* 0x08: effect id; <= 0 = none */
} UnitBeam; /* 0x1c bytes */

typedef struct UnitEngineFx {
    s32 sound;               /* 0x00: sound id; <= 0 = none */
    u32 unknown_04;
    s32 effect;              /* 0x08: effect id */
    s32 point;               /* 0x0c */
    s32 interval;            /* 0x10: ticks */
} UnitEngineFx;

/* S10's view of UnitDef: S15 has merged it (s15.h). Kept as an alias. */
typedef UnitDef UnitFxDef;

typedef struct UnitEngineState {
    s32 sound;               /* 0x00: handle of the engine sound; 0 = not started */
    u32 next_fx_time;        /* 0x04: g_gameTime; 0 = not started */
} UnitEngineState;

/* S10's view of UnitSlots (beams 0x14, tread_uv 0x18, engine 0x28, gun_calls 0x38, launcher_calls 0x3c): S15
 * has merged it (s15.h). Kept as an alias. */
typedef UnitSlots UnitFxState;

#define UNIT_FX_DEF(u) ((UnitFxDef *)UNIT_DEF(u))       /* u: a UnitExt */
#define UNIT_FX(u) ((UnitFxState *)UNIT_SLOTS(u))       /* u: a UnitExt */
#define UNIT_PLAYER_NUM(u) (*(s32 *)((u8 *)(u) + 0x128)) /* 1..12; S22's fn_8c067c64(num - 1) gives a colour */
#define UNIT_BEAM_MASK(u) (*(u32 *)((u8 *)(u) + 0x214))  /* Unit_UpdateBeams: bit per beam (from 1 or 4); the
                                                          * same word is s04.h's UNIT_WHEEL_DRIVE_MASK */
#define UNIT_BEAM_PLAYER_NUM_MAX 12

/* RigidBody points (S29 has not declared them): transforms relative to the body position. */
#define BODY_POINTS(b) (*(Transform **)((u8 *)(b) + 0x44))
#define BODY_POINT_COUNT(b) (*(const s32 *)((const u8 *)(b)->model + 0x40))
/* RigidBody word 0x38: S11's controller; its floats 0x146c and 0x1470 are steering inputs. */
#define BODY_CONTROL(b) (*(u8 **)((u8 *)(b) + 0x38))

/* Kind data words (EntityExtBase) S29 has not declared. Word 0x144 is s06.h's UnitExt.meter_shown: nonzero
 * stops a tracer's impulse; > 0 makes Contact_PlayImpactSound play SOUND_UNIT_IMPACT. */
#define ENTITY_EXT_FLOW(x) (*(ZoneFlow *)((u8 *)(x) + 0x90))
#define ENTITY_EXT_LAST_PROJECTILE(x) (*(Projectile **)((u8 *)(x) + 0xb4)) /* tested in a collision */
#define ENTITY_EXT_SHOT_BY(x) (*(Entity **)((u8 *)(x) + 0xbc))      /* owner of the last tracer hit */
#define ENTITY_EXT_ACCEL(x) (*(ZoneAccel *)((u8 *)(x) + 0xd8))             /* accel_dir, accel_scale */
#define ENTITY_EXT_GRAVITY_ZONE(x) (*(s32 *)((u8 *)(x) + 0xe8))            /* > 0: a push zone's id */
#define ENTITY_EXT_SAVED_ACCEL(x) (*(ZoneAccel *)((u8 *)(x) + 0xec))       /* restored on leaving */
#define ENTITY_EXT_VALUE_150(x) (*(u32 *)((u8 *)(x) + 0x150))              /* kind >= 9 */
#define ENTITY_KIND_MIN_VALUE_150 9

/* Entity.state_flags bits S10 reads (s06.h, s19.h and s29.h have the others; Entity_UpdateZones skips an
 * entity with s19.h's ENTITY_STATE_NO_GRID, 0x10). */
#define ENTITY_STATE_IN_FLOW 0x00040000u   /* set by Entity_UpdateZones in a flow zone */
#define ENTITY_STATE_BEAMS 0x00002000u     /* Unit_UpdateBeams runs */

/* EntityMotion.flags bit (s26.h) tested by Entity_TestMotionFlag20 (entity kind >= ENTITY_KIND_MIN_ATTACH). */
#define ENTITY_MOTION_FLAG_20 0x20u

/* UnitExt.player looks like a Viewport (Player.entity and VIEWPORT_ENTITY are both word 0x84):
 * use s15.h's VIEWPORT_* macros on a Player. VIEWPORT_HUD_OFF (0x94) == 0: the unit's sounds play unplaced
 * (Entity_UsesPositionalSound); VIEWPORT_LOCK (0x14c): the locked entity, homing lasts while it == target. */
#define VIEWPORT_FOG_POS(vp) ((Vec3 *)((u8 *)(vp) + 0x1a8)) /* Viewport_UpdateFogZone tests this point */

/* An aiming source for Self_IsTargetInCone: flags select one of two point records. */
#define AIM_SOURCE_B 0x2u
#define AIM_SOURCE_A 0x1u

typedef struct AimPoint {
    u32 unknown_00;
    s32 point;               /* 0x04: body point of the current entity (the cone's apex) */
} AimPoint;

typedef struct AimSource {
    u32 flags;               /* 0x00: AIM_SOURCE_*; B wins */
    u32 unknown_04;
    AimPoint a;              /* 0x08 */
    u8 unknown_10[0x20];
    AimPoint b;              /* 0x30 */
} AimSource;

/* Codes of Entity_OnAnimEvent, the animation event handler (s04.h's AnimEventFn, g_animEventHandler) acting on
 * g_animEventEntity. */
#define ANIM_EVENT_EFFECT 200        /* arg1 effect id, arg2 body point: Effect_Spawn following the point */
#define ANIM_EVENT_SOUND 202         /* arg1 sound id: played at the entity */

/* ---- Game values (Game_SetValue) ---- */

#define GAME_VALUE_COUNT 16
#define GAME_VALUE_HUD_TEAM 4        /* g_hudTeam; SOUND_VALUE_SET when it changes (unless to 8) */
#define GAME_VALUE_TALLY_FIRST 8     /* 8..11: g_playerTallies[index - 8].counts[value]++ */
#define GAME_VALUE_TEAM_TALLY_FIRST 12 /* 12..15: team_count++ of each player of team index - 12 */
#define PLAYER_COUNT 4

typedef struct PlayerSetup {
    s32 team;                /* 0x00: reset to the player index */
    s32 choice;              /* 0x04: icon / choice index (g_menuIconNodes; FrontEnd commands 2..3 return it + 1) */
    s32 state;               /* 0x08: 3 = joined; reset to 0 (Menu_DrawMatchResult tests < 2) */
    u32 unknown_0c;
    u32 unknown_10;
    s32 value_14;            /* 0x14: 0 makes FrontEnd commands 2..3 return -1; reset to 1 */
    u32 unknown_18;
    s32 value_1c;            /* 0x1c: reset to 0 */
    s32 value_20;            /* 0x20: reset to 1 */
    s32 blue_panel;          /* 0x24: nonzero: blue panel colours instead of red */
} PlayerSetup; /* 0x28 bytes */

/* Counters per player (g_playerTallies[player]); S07 and S22 read them. */
typedef struct PlayerTally {
    s32 counts[4];           /* 0x00: Game_SetValue(v, 8 + player) adds 1 to counts[v] (v 0..3) */
    s32 team_count;          /* 0x10: Game_SetValue index 12..15 */
} PlayerTally; /* 0x14 bytes */

#define SOUND_CACHE_COUNT 8          /* g_cachedSounds: keys 0x37..0x3b, then 0x85, 0x86, 0x87 */
#define RANDOM_SLOT_COUNT 10         /* RandomSlot_Pick */

#endif
