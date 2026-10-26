/* S08: collision shapes and their tests (point inside, ray hit, overlap and contact of shape pairs), body
 * against body collision through the spatial grid, pickups, and pruning of grid cells.
 * BodyShape and RigidBody are S29's, the shape records ShapeBox / ShapeCylinder / ShapeHull S25's, CollSphere
 * S28's, Contact S13's, LibContact and the Lib_* shape tests the SDK's. */
#ifndef S08_H
#define S08_H

/* ---- Shape records ----
 * A model's shapes are records one after another (Shape_Next steps over one). Each record is a 4-byte header
 * (u8 type BODY_SHAPE_*: BOX 0, SPHERE 1 in s29.h, CYLINDER 2, HULL 3 in s25.h; u8 flags, u16) and a body.
 * The per-type tests take a pointer to the body, the record plus 4 (SHAPE_BODY). When a list has more than one shape, its first record is a bounding shape: a list
 * with count n is the first record and n more (count 0: the first record alone). */

/* The bounding sphere at the start of every shape body (a sphere shape is only this). */
typedef struct ShapeBound {
    Vec3 center;             /* 0x00: relative to the shape's owner */
    f32 radius;              /* 0x0c */
} ShapeBound; /* 0x10 bytes */

/* Body of a BODY_SHAPE_BOX record (ShapeBox + 4). */
typedef struct BoxBody {
    ShapeBound bound;        /* 0x00 */
    Vec3 center;             /* 0x10 */
    Mat3 axes;               /* 0x1c: unit axes, one per row */
    Vec3 half_size;          /* 0x40: scales the rows of axes (Box_GetCorners) */
} BoxBody; /* 0x4c bytes */

/* Body of a BODY_SHAPE_CYLINDER record (ShapeCylinder + 4): a tapered capsule. */
typedef struct CylinderBody {
    ShapeBound bound;        /* 0x00: fitted by Shape_FitCylinderBound */
    Vec3 end_a;              /* 0x10 */
    Vec3 end_b;              /* 0x1c */
    f32 radius_a;            /* 0x28 */
    f32 radius_b;            /* 0x2c */
} CylinderBody; /* 0x30 bytes */

/* Body of a BODY_SHAPE_HULL record (ShapeHull + 4): a convex hexahedron. */
#define HULL_CORNERS 8
#define HULL_FACES 6
typedef struct HullBody {
    ShapeBound bound;        /* 0x00 */
    Vec3 corners[HULL_CORNERS]; /* 0x10: corner 0 and 6 are opposite */
    Vec3 normals[HULL_FACES];   /* 0x70: outward face normals */
} HullBody; /* 0xb8 bytes */

typedef union ShapeBody {
    ShapeBound bound;        /* BODY_SHAPE_SPHERE */
    BoxBody box;             /* BODY_SHAPE_BOX */
    CylinderBody cylinder;   /* BODY_SHAPE_CYLINDER */
    HullBody hull;           /* BODY_SHAPE_HULL */
} ShapeBody;

/* The body of shape record s (a BodyShape *). */
#define SHAPE_BODY(s) ((ShapeBody *)((u8 *)(s) + 4))

/* A box as a hull (Ray_HitBox, the box tests): corners from Box_GetCorners(axes, half_size, center), and the
 * normals +axes[2], -axes[0], -axes[1], +axes[0], +axes[1], -axes[2] (in this order). */

/* Corner indices of each hull face (g_hullFaceCorners), as Ray_HitHull walks them. */
#define HULL_FACE_CORNERS 4

/* ---- Shape pairs ----
 * A shape placed in the world: the record and the offset its positions are relative to (the owner's position). */
typedef struct ShapeRef {
    const BodyShape *shape;  /* 0x00 */
    Vec3 offset;             /* 0x04 */
} ShapeRef; /* 0x10 bytes */

/* The pair tables are indexed by a->shape->type * 4 + b->shape->type. Every test first checks the two bounding
 * spheres (Lib_SphereOverlap). A pair with b before a in type order swaps its arguments and calls the other
 * order (the contact versions then negate the normal). */
#define SHAPE_PAIR_INDEX(a, b) ((a) * 4 + (b))
#define SHAPE_PAIR_COUNT 16

/* Nonzero when the two shapes touch (g_shapeOverlapFns). */
typedef u32 (*ShapeOverlapFn)(const ShapeRef *a, const ShapeRef *b);
/* How Shape_OverlapsBody calls a g_shapeOverlapFns entry: body is still in r6. No entry reads it; the judge
 * compares it (decision 8). */
typedef u32 (*ShapeOverlapBodyFn)(const ShapeRef *a, const ShapeRef *b, const RigidBody *body_r6);

/* Nonzero when the two shapes touch; fills out (normal from b towards a, depth) (g_shapeContactFns). */
typedef u32 (*ShapeContactFn)(LibContact *out, const ShapeRef *a, const ShapeRef *b);
/* How Shape_ContactBody calls a g_shapeContactFns entry: body is still in r7. No entry reads it; the judge
 * compares it (decision 8). */
typedef u32 (*ShapeContactBodyFn)(LibContact *out, const ShapeRef *a, const ShapeRef *b, const RigidBody *body_r7);

/* ---- Bodies ----
 * RigidBody word 0x3c and model word 0x38 (S29 has not declared them; S28 calls them RIGIDBODY_RAY_SHAPE and
 * BODYMODEL_RAY_DATA): the world-space copy of the body's shapes (positions relative to xform.pos) and the
 * shape count of the list (see Shape records). A MeshNode has the same head and is passed as a RigidBody. */
#define BODY_SHAPES(b) (*(const BodyShape **)((u8 *)(b) + 0x3c))
#define BODY_SHAPE_COUNT(b) (*(s32 *)((u8 *)(b)->model + 0x38))

/* Shape_ContactBody averages the contacts whose depth is within CONTACT_MERGE_DEPTH of the deepest one and
 * whose normal is within Math_Cos(CONTACT_MERGE_ANGLE) of it (an angle in 0x10000-per-turn units). */
#define CONTACT_MERGE_DEPTH 1.0f
#define CONTACT_MERGE_ANGLE 1024

/* ---- Spatial grid words S28 has not declared ---- */
#define GRID_FRAME(g) (*(u32 *)((u8 *)(g) + 0x08))       /* stamp of the current collision frame */
#define GRID_LINK_COUNT(g) (*(s32 *)((u8 *)(g) + 0x58))  /* links in all cells; pruning decrements it */
#define GRID_CELL_SHAPE(g) ((const BodyShape *)((u8 *)(g) + 0x5c)) /* a ShapeBox of one cell, at the cell's
                                                                    * min corner (0x50 bytes) */
#define GRID_CELL_LIGHTS(c) (*(GridLink **)((u8 *)(c) + 0x08))     /* GridCell's third list: the lights */
#define GRID_LINK_FREE 0     /* GridLink.type of an unlinked link */

/* ---- Lights in the grid (GRID_NODE_LIGHT nodes) ---- */
#define LIGHT_MODE_DIRECTIONAL 0 /* not in the grid; Light_SetupFromKind negates the position */
#define LIGHT_MODE_POINT_A 1 /* a sphere of radius sqrt(max(near_sq, far_sq)) */
#define LIGHT_MODE_POINT_B 2 /* as LIGHT_MODE_POINT_A */
#define LIGHT_MODE_SPOT 3    /* a cone along the third column of the light's rotation */

/* Kind data (Entity.ext) of a light entity (kind 3; Entity.body is its Light). Light_SetupFromKind (S07) reads
 * the angles, the distances and on. */
typedef struct LightExt {
    u8 unknown_00[0xc];
    s32 angle_x;             /* 0x0c: Euler angles of the light (Mat3_FromEuler), modes 0 and 3 */
    s32 angle_y;             /* 0x10 */
    s32 angle_z;             /* 0x14 */
    u8 unknown_18[0x3c];
    s32 mode;                /* 0x54: LIGHT_MODE_*; other values are not in the grid */
    u32 on;                  /* 0x58: nonzero = the light is on (LIGHT_ON) */
    u8 unknown_5c[0xc];
    f32 near_dist;           /* 0x68: Light_SetRange's near distance */
    f32 cone_length;         /* 0x6c: the far distance (Light_SetRange); cone radius at the far end =
                              * cone_length * tan(cone_angle / 2) */
    s32 inner_angle;         /* 0x70: inner cone angle (Light_SetCone gets Math_Tan(inner_angle / 2)) */
    s32 cone_angle;          /* 0x74: outer cone angle, 0x10000 per turn */
} LightExt;

#define ENTITY_LIGHT_EXT(e) ((LightExt *)(e)->ext.base)

/* ---- Pickups ----
 * A pickup entity is on the world's pickup list (GameWorld word 0x210, count 0x218, linked by
 * PickupExt.next). A unit whose body overlaps it gets Pickup_Apply(type, amount, unit). A WorldObject is a
 * pickup too: Pickup_Apply(obj->count, obj->value_c8, unit), then World_FreeObject. */
#define WORLD_PICKUPS(w) (*(Entity **)((u8 *)(w) + 0x210))
#define WORLD_PICKUP_COUNT(w) (*(s32 *)((u8 *)(w) + 0x218))
#define PICKUP_NO_RESPAWN 0xffffffffu  /* PickupExt.respawn_time: taken for good */

typedef struct PickupExt {
    u8 unknown_00[0xc4];
    s32 type;                /* 0xc4: PICKUP_* (s06.h) */
    s32 amount;              /* 0xc8 */
    s32 respawn_delay;       /* 0xcc: ticks; 0 = no respawn */
    u32 respawn_time;        /* 0xd0: 0 = available; else g_gameTime when it comes back, or PICKUP_NO_RESPAWN */
    Entity *next;            /* 0xd4: next on the pickup list */
} PickupExt;

#define ENTITY_PICKUP_EXT(e) ((PickupExt *)(e)->ext.base)

/* ---- Entity collisions (Entity_CollideBodies) ---- */
#define ENTITY_KIND_STATIC 5         /* EntityDesc.kind of an entity that never moves: RigidBody_CollideStatic */
#define ENTITY_KIND_THROTTLE_MIN 10  /* kinds 10..12 slow their throttle on impact (Unit_ApplyImpactThrottle) */
/* Entity.state_flags: ENTITY_STATE_LINKED (s26.h) or bit 0x400000. Such an entity does not collide with its
 * ENTITY_LINK_OTHER or ENTITY_LINK (s26.h, word 0x98). */
#define ENTITY_STATE_ANY_LINK 0x600000u
#define ENTITY_LINK_OTHER(e) (*(Entity **)((u8 *)(e) + 0x90)) /* the carrier (s04.h's ENTITY_CARRIER) */
#define ENTITY_IMPACT_FRAME(e) (*(u32 *)((u8 *)(e) + 0x74)) /* GRID_FRAME of its last impact sound */
#define ENTITY_SAFE_XF(e) ((Transform *)((u8 *)(e) + 0x390)) /* list B: the body transform of the last
                                                               * frame without a collision */
#define RIGID_HELD_OR_DISABLED 0x6u  /* RIGID_HELD | RIGID_DISABLED */

/* UnitExt words S06 has not declared (Unit_ApplyImpactThrottle). The throttle (UnitExt.throttle) ramps to
 * -speed / limit, clamped to -1..1, over impact_ramp_ticks / 2 ticks (S14's fn_8c01484a). */
#define UNIT_IMPACT_RAMP_TICKS(u) (*(s32 *)((u8 *)(u) + 0x170))
#define UNIT_SPEED_LIMIT_BACK_10(u) (*(f32 *)((u8 *)(u) + 0x2cc))  /* kind 10, moving backwards */
#define UNIT_SPEED_LIMIT_FWD_10(u) (*(f32 *)((u8 *)(u) + 0x2d0))   /* kind 10, moving forwards */
#define UNIT_SPEED_LIMIT_11(u) (*(f32 *)((u8 *)(u) + 0x2e0))       /* kind 11 */
#define UNIT_SPEED_LIMIT_ZERO_12(u) (*(f32 *)((u8 *)(u) + 0x2f0))  /* kind 12, speed 0 */
#define UNIT_SPEED_LIMIT_12(u) (*(f32 *)((u8 *)(u) + 0x2f4))       /* kind 12 */

#endif
