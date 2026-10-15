/* S29: rigid-body physics, 3D vector/matrix/quaternion helpers, angle limits, viewport camera attach. */
#ifndef S29_H
#define S29_H

/* Vec3, Mat3, Quat and Transform are in common.h. s29.h may use the types of the headers before s15.h in
 * types.h (s01, s06, s17, s19, s20, s21, s26 ...) by value; later ones only through struct tags. */

/* ---- Rigid bodies ---- */

struct RigidDynamics;

/* A per-body hook called before and after each integration step. */
typedef void (*RigidStepFn)(Transform *xf, struct RigidDynamics *dyn);

/* The motion state of a rigid body (it lives at RigidBody.dyn). */
typedef struct RigidDynamics {
    Mat3 inv_inertia;        /* 0x00: inverse inertia in body space */
    Mat3 inv_inertia_world;  /* 0x24: rot * inv_inertia * rot^T */
    Vec3 accel;              /* 0x48: linear acceleration for this step */
    Vec3 velocity;           /* 0x54 */
    Vec3 torque;             /* 0x60: change of angular momentum per unit time */
    Vec3 ang_velocity;       /* 0x6c: inv_inertia_world * ang_momentum */
    Vec3 ang_momentum;       /* 0x78 */
    f32 mass;                /* 0x84 */
    u32 unknown_88;          /* 0x88: the owner (struct Entity *); Physics_StepUpright/Physics_StepStabilize pass it */
    RigidStepFn pre_step;    /* 0x8c: NULL = none */
    RigidStepFn post_step;   /* 0x90: NULL = none */
} RigidDynamics; /* 0x94 bytes */

/* BodyShape.type (BodyShape_GetSize: box 0x50 bytes, sphere 0x14, cylinder 0x34, hull 0xbc; BODY_SHAPE_SIZE_* in
 * s01.h). BODY_SHAPE_CYLINDER 2 and BODY_SHAPE_HULL 3 are in s25.h. */
#define BODY_SHAPE_BOX 0
#define BODY_SHAPE_SPHERE 1

/* A collision shape record. Every type starts with the 0x14-byte head (type, flags, bounding sphere): a sphere is
 * only the head (s28.h's CollSphere). The box fields follow for BODY_SHAPE_BOX; S25's ShapeBox/ShapeCylinder/
 * ShapeHull and s08.h's ShapeBody give the other types. Shape lists are walked by record size (Shape_Next). */
typedef struct BodyShape {
    u8 type;                 /* 0x00: BODY_SHAPE_* */
    u8 flags;                /* 0x01 */
    u16 unknown_02;
    Vec3 center;             /* 0x04: bounding sphere centre (every type) */
    f32 radius;              /* 0x10: bounding sphere radius (every type; the whole shape for a sphere) */
    Vec3 box_center;         /* 0x14: BODY_SHAPE_BOX */
    Mat3 axes;               /* 0x20: BODY_SHAPE_BOX: its rows are scaled by size */
    Vec3 size;               /* 0x44: BODY_SHAPE_BOX, full edge lengths */
} BodyShape; /* 0x50 bytes for a box */

/* The model data of a body: S17's Mesh seen from the physics side (same words). The main shape is at
 * (const u8 *)model + model->shape_offset, the extra shapes at + shapes_offset. */
typedef struct BodyModel {
    u32 unknown_00;
    u32 shape_offset;        /* 0x04: the main BodyShape */
    u8 unknown_08[0x4];
    Vec3 offset;             /* 0x0c: Mesh.offset (the mesh centre offset) */
    s32 count_18;           /* 0x18: a count of 0x34-byte items (MeshNode_GetScratchSizeA) */
    u8 unknown_1c[0x14];
    u32 total_polys;         /* 0x30: Mesh.total_polys */
    u32 group_offset;        /* 0x34: Mesh.group_offset */
    s32 shape_count;         /* 0x38: extra BodyShapes (n: a bounding record plus n records; 0 = one record) */
    u32 shapes_offset;       /* 0x3c: byte offset of the extra shapes from the model */
    s32 point_count;         /* 0x40: model points (RigidBody.points; 0x30 bytes each) */
} BodyModel;

/* RigidBody.flags */
#define RIGID_ASLEEP 0x1u     /* not simulated until woken */
#define RIGID_HELD 0x2u       /* put to sleep by Entity_SetBodyHeld */
#define RIGID_DISABLED 0x4u   /* never woken by Physics_UpdateListB */

/* A body with physics. Its head (to 0x48) is S17's MeshNode; Projectile (s10.h) has the same head and is passed
 * where a RigidBody is expected. */
typedef struct RigidBody {
    Transform xform;         /* 0x00 */
    u32 node_flags;          /* 0x30: flags of the transform node (S19; MESH_NODE_* in s25.h) */
    BodyModel *model;        /* 0x34: S19 reads a parent pointer here for kinds < 7 */
    u8 *control;             /* 0x38: the unit's controller (S11; steering floats at +0x146c, +0x1470); with
                              * ENTITY_STATE_BEAMS, Entity_GetJointPoses uses it as the pose array (S04) */
    const BodyShape *shapes; /* 0x3c: world-space copy of the model's shapes, relative to xform.pos */
    u8 *scratch;             /* 0x40: MeshNode.scratch */
    Transform *points;       /* 0x44: posed model points, relative to the body position */
    u8 *model_points;        /* 0x48: 0x34 bytes each (S10's 8c0113b8) */
    f32 restitution;         /* 0x4c */
    f32 friction;            /* 0x50 */
    RigidDynamics dyn;       /* 0x54 */
    Vec3 rest_pos;           /* 0xe8: position when the still check last restarted */
    Vec3 rest_axis_x;        /* 0xf4: xform.rot.row[0] at that time */
    Vec3 rest_axis_y;        /* 0x100: xform.rot.row[1] at that time */
    s32 still_frames;        /* 0x10c: steps spent near the rest pose */
    s32 unknown_110;         /* 0x110: cleared by Entity_ResetBody */
    u32 flags;               /* 0x114: RIGID_* */
    /* Unit bodies (kinds 10..12) continue past 0x118: s03_spawn.h's UnitBodyK10/K11/K12, reached with
     * ENTITY_BODY_K10(e) etc. (s04.h's and s12.h's BODY_* macros name some of the same words). */
} RigidBody;

#include "s29_entity.h"
#include "s29_world.h"

/* ---- Angle limits ---- */

/* AngleLimits.flags */
#define ANGLE_LIMIT_FIRST_SET 0x01u
#define ANGLE_LIMIT_SECOND_SET 0x02u
#define ANGLE_LIMIT_SECOND_RANGE 0x10u
#define ANGLE_LIMIT_FIRST_RANGE 0x20u

/* One limit; min and max are 16-bit angles (0x10000 = full turn). */
typedef struct AngleLimit {
    s32 value_a;
    s32 value_b;
    s32 min;                 /* signed: -0x7fff..0x8000 */
    s32 max;                 /* 0..0xffff */
    s32 value_c;
} AngleLimit; /* 0x14 bytes */

typedef struct AngleLimits {
    u32 flags;               /* 0x00: ANGLE_LIMIT_* */
    u32 unknown_04;
    AngleLimit first;        /* 0x08 */
    u8 unknown_1c[0x14];
    AngleLimit second;       /* 0x30 */
} AngleLimits;

#endif
