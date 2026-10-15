/* S28: entity damage and activity setters, explosions (damage and impulse to every body in a sphere, found
 * through the world's spatial grid), grid ray queries and ground probes, small Vec3 helpers, rigid-body
 * impulses and ray casts. */
#ifndef S28_H
#define S28_H

/* Vec3, Transform, Entity, RigidBody and GameWorld (S29) are needed by value; s29.h only depends on
 * common.h and s19.h, which come before this header. */
#include "s29.h"

/* ---- Spatial grid ----
 * The world's entities are linked into a 3D grid of cells. A query visits each entity once: Grid_NewQuery
 * increments grid->stamp, and an entity whose ENTITY_GRID_STAMP equals it was already visited. */

#define GRID_LINK_ENTITY 1   /* GridLink.type */

typedef struct GridLink {
    struct GridLink *next;   /* 0x00: NULL = end of the cell's list */
    Entity *entity;          /* 0x04: when type == GRID_LINK_ENTITY */
    s32 type;                /* 0x08 */
} GridLink;

typedef struct GridCell {
    GridLink *head;          /* 0x00: entities (and the other link types of s01/s10/s10_fx.h) */
    GridLink *occluders;     /* 0x04: GRID_LINK_OCCLUDER links (GRID_CELL_OCCLUDERS, s25.h) */
    GridLink *lights;        /* 0x08: GRID_CELL_LIGHTS (s08.h) */
} GridCell; /* 0xc bytes */

typedef struct SpatialGrid {
    u32 stamp;               /* 0x00: query counter (Grid_NewQuery) */
    u32 unknown_04;
    u32 frame;               /* 0x08: stamp of the current collision frame (GRID_FRAME, s08.h) */
    Vec3 min;                /* 0x0c: the grid's bounds */
    Vec3 max;                /* 0x18 */
    Vec3 cell_len;           /* 0x24: the size of one cell (GRID_CELL_SIZE, s25.h) */
    Vec3 cell_size;          /* 0x30: despite the name, cells per unit (1 / cell_len): positions are multiplied
                              * by it; passed with min to the ray walk */
    s32 dim_x;               /* 0x3c: cells along x */
    s32 dim_y;               /* 0x40 */
    s32 dim_z;               /* 0x44 */
    s32 link_capacity;       /* 0x48: links in the pool (placed after the cells by Grid_Init) */
    GridLink *links;         /* 0x4c: the first link of the pool */
    GridLink *links_end;     /* 0x50: links + link_capacity */
    GridLink *link_cursor;   /* 0x54: where Grid_AllocLink looks for the next free link; wraps at links_end */
    s32 link_count;          /* 0x58: links in all cells; pruning decrements it (GRID_LINK_COUNT) */
    BodyShape cell_box;      /* 0x5c: a box shape of one cell at the cell's min corner (GRID_CELL_SHAPE) */
    GridCell cells[1];       /* 0xac: dim_x * dim_y * dim_z cells; cell (x, y, z) is cells[x + y * dim_x +
                              * z * dim_x * dim_y] */
} SpatialGrid;

/* The spatial grid of a world (GameWorld + 0xcc: GameWorld.mem.grid). */
#define WORLD_GRID(w) (*(SpatialGrid **)((u8 *)(w) + 0xcc))

/* Entity word 0x6c (Entity.grid_stamp): the grid stamp of the last query that visited it. */
#define ENTITY_GRID_STAMP(e) (*(u32 *)((u8 *)(e) + 0x6c))

/* A range of grid cells: min inclusive, max exclusive (empty when a min equals its max). */
typedef struct GridRange {
    s32 min_x, min_y, min_z;
    s32 max_x, max_y, max_z;
} GridRange;

/* An axis-aligned box. */
typedef struct Aabb {
    Vec3 min;
    Vec3 max;
} Aabb; /* 0x18 bytes */

/* A ray through the grid. The walk calls a GridCellFn for each cell on the ray, nearest first; the
 * callback tests the cell's entities and records the nearest hit. */
typedef struct GridQuery {
    Entity *ignore;          /* 0x00: entity skipped by the callbacks (NULL = none) */
    Vec3 origin;             /* 0x04 */
    Vec3 dir;                /* 0x10: unit vector */
    f32 max_dist;            /* 0x1c */
    f32 hit_dist;            /* 0x20: starts at max_dist; the nearest hit so far */
    Vec3 hit_pos;            /* 0x24 */
    u32 hit;                 /* 0x30: 0 = nothing hit */
} GridQuery; /* 0x34 bytes */

typedef s32 (*GridCellFn)(s32 x, s32 y, s32 z, GridQuery *q);

/* Grid_WalkRay (fn 8c0448e4) and Grid_RayQuery take a float in fr5 that they only pass through; the
 * judge compares it. Callers pass in pass_fr5 the last float they computed before the call:
 * Entity_ProbeDown / Entity_ProbeDownFrom pass the y argument they gave Vec3_Set. unused_fr4: pass 0. */

#define GRID_PROBE_FAR 1000000000.0f  /* Entity_ProbeDown: max_dist */
#define GRID_PROBE_NEAR 100.0f        /* Entity_ProbeDownFrom: max_dist */

/* ---- Collision shapes ---- */

/* A sphere shape (the sphere form of S29's BodyShape). */
typedef struct CollSphere {
    u8 type;                 /* 0x00: BODY_SHAPE_SPHERE */
    u8 flags;                /* 0x01: 0 */
    u16 value_02;            /* 0x02: 0 */
    Vec3 center;             /* 0x04 */
    f32 radius;              /* 0x10 */
} CollSphere; /* 0x14 bytes */

/* Where a shape touches a body (filled by S08's Shape_ContactBody(contact, shape, offset, body), which writes all
 * 0x1c bytes; S13's Contact has the same layout). */
typedef struct CollContact {
    Vec3 point;              /* 0x00 */
    Vec3 normal;             /* 0x0c: the impulse direction */
    f32 depth;               /* 0x18 */
} CollContact; /* 0x1c bytes */

/* RigidBody word 0x3c (RigidBody.shapes) and BodyModel word 0x38 (BodyModel.shape_count, a count although this
 * macro reads it as a pointer): the two shape inputs of the body ray test (S08's fn_8c05fe5c).
 * RigidBody_CastRay returns g_floatMax when either is 0. */
#define RIGIDBODY_RAY_SHAPE(b) (*(void **)((u8 *)(b) + 0x3c))
#define BODYMODEL_RAY_DATA(m) (*(void **)((u8 *)(m) + 0x38))

/* RigidBody_CastRay calls fn_8c05fe5c(body, RIGIDBODY_RAY_SHAPE(body), BODYMODEL_RAY_DATA(body->model),
 * hit, origin->x, origin->y, origin->z, dir): the original passes *origin by value and dir on the stack
 * (the judge checks only r4..r7). */

/* ---- Explosions ----
 * Explosion_Apply(source, center, damage, radius, force): for each active, not halted entity other than
 * source whose body touches the sphere: set its attacker; if damageable, cast a ray from center towards
 * the contact; within radius the damage falls off linearly with the distance (falloff = (radius - dist) /
 * radius, or 1 when radius < EXPLOSION_MIN_RADIUS); farther, a graze does EXPLOSION_GRAZE_DAMAGE with
 * falloff EXPLOSION_GRAZE_FALLOFF. Invulnerable entities take no damage. Then, unless the body is held or
 * disabled, wake it and push it at the contact along the contact normal with
 * force * falloff * EXPLOSION_IMPULSE_SCALE. */
#define EXPLOSION_MIN_RADIUS 0.0001f
#define EXPLOSION_GRAZE_DAMAGE 10
#define EXPLOSION_GRAZE_FALLOFF 0.099999994f  /* exactly this float, not 0.1f */
#define EXPLOSION_IMPULSE_SCALE 0.00005f

/* Explosion_ApplyDesc reads its radius from a description. */
typedef struct ExplosionDesc {
    s32 damage;              /* 0x00: S10's WeaponDamage has the same layout */
    f32 radius;              /* 0x04: > 0 */
} ExplosionDesc;

/* RigidBody_ApplyImpulse: velocity += impulse / (mass * RIGID_IMPULSE_MASS_SCALE);
 * ang_momentum += (point - pos) x impulse; ang_velocity = inv_inertia_world * ang_momentum
 * (S25's fn_8c062d38(out, m, v)). */
#define RIGID_IMPULSE_MASS_SCALE 0.000001f

/* ---- Damage ---- */

#define ENTITY_KIND_MIN_FLAGS 5  /* Entity_SetActive, Entity_SetBlocking, Entity_Explode */
#define ENTITY_KIND_MIN_UNIT 7   /* Entity_Damage: the entity has UnitExt data */

/* Unit_RumbleOnDamage calls S14's fn_8c066cb8(port, strength, a, b, 8): the 8 is a stack argument.
 * Damage >= RUMBLE_HEAVY_DAMAGE: (3, 30, 500); otherwise (1, 20, 150). No rumble when g_gameMode != 0. */
#define RUMBLE_HEAVY_DAMAGE 500

#endif
