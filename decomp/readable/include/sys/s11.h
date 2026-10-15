/* S11: vector/matrix library (fipr-based), camera math, aim joints, spline paths, viewport camera update. */
#ifndef S11_H
#define S11_H

/* Vec2, Vec3, Mat3, Quat and Transform are in common.h. Entity, RigidBody, RigidDynamics and Viewport are in
 * s29.h (included after this header): use them by pointer as struct Entity * etc. here. */
struct Entity;

/* Angles are 16-bit binary angles: 0x10000 is a full turn (the unit of fsca). */
#define ANGLE_FULL_TURN 0x10000
#define ANGLE_HALF_TURN 0x8000
#define ANGLE_QUARTER_TURN 0x4000

/* Some prototypes carry f32 parameters named unused_frN and pass_frN. The original function never reads them,
 * but the test harness compares the float register they sit in (fr4 + position among the f32 parameters) at
 * every call. unused_frN: pass 0.0f. pass_frN: pass the value the caller had in that register (a caller that
 * has a pass_frN parameter of its own passes it through). */

/* Out-parameters: a local passed as an out pointer (Mat3_ToEuler, CamAngles_FromDir, Entity_GetCamView, ...) and
 * read back afterwards must be initialised to 0 first. The checker does not run callees, so the original reads
 * the zeroed stack slot. */

/* Shared tails are code, not functions: write the tail inline (as raw.c does), never as a call.
 * Vec3_NormalizeOrZero and Vec3_NormalizeSafe end in the scale-and-store tail of Vec3_Normalize (0x8c061308).
 * The 1e-12f threshold at 0x8c061374 sits in a pool shared by Vec3_NormalizeOrZero and Vec3_NormalizeSafe, and
 * the checker varies it, so read it as g_vecNormalizeEpsilon (compare len_sq > g_vecNormalizeEpsilon), never as
 * the literal 1e-12f.
 * Mat3_Mul (out = a x b) runs S27's Transform_Mul body (0x8c0615e4) with Xmtrx_LoadMat3 / Xmtrx_StoreMat3 in
 * place of the Transform loader / storer: Xmtrx_LoadMat3(b); save fr12..fr15; sh4_frchg(); load a through the
 * address the first load returned in r0 (see readable Transform_Mul); sh4_ftrv_fv(0, 4, 8, 12); sh4_frchg();
 * Xmtrx_StoreMat3(out); restore fr12..fr15. */

/* ---- Aim joints (turret-like joints turned toward a target entity) ---- */

/* AimJoint.flags */
#define AIM_PITCH 0x01u        /* pitch axis is driven */
#define AIM_YAW 0x02u          /* yaw axis is driven */
#define AIM_HAS_TARGET 0x08u   /* without it, both axes are reset to angle 0 */
#define AIM_CLAMP_YAW 0x10u    /* yaw is clamped to [yaw.min, yaw.max] */
#define AIM_CLAMP_PITCH 0x20u  /* pitch is clamped to [pitch.min, pitch.max] */

/* The model node an axis turns: AimNode_SetTarget (S04, 8c014a74) sets the target and the turn speed, AimNode_Step
 * moves current toward target. Angles are 16-bit (low bits of the words). */
typedef struct AimNode {
    RateCounter rate;          /* 0x00: s04.h; rate = turn speed toward the target, sign = direction */
    s32 current;               /* 0x0c: the current angle (was base_angle) */
    u32 target;                /* 0x10: the target angle (was angle) */
} AimNode; /* 0x14 bytes */

/* One rotation axis of an aim joint. Points are indices into the body's model points (0x34 bytes each). */
typedef struct AimAxis {
    s32 pivot_point;           /* 0x00: model point the axis turns about; also the joint index: the angle goes to
                                * Entity_GetJointPoses(e)[1 + pivot_point] (rot_x for pitch, rot_y for yaw) */
    s32 muzzle_point;          /* 0x04: model point that must face the target */
    s32 min;                   /* 0x08: clamp range (signed angles) */
    s32 max;                   /* 0x0c */
    u32 node_arg;              /* 0x10: the turn speed passed to AimNode_SetTarget */
    AimNode node;              /* 0x14 */
} AimAxis; /* 0x28 bytes */

typedef struct AimJoint {
    u32 flags;                 /* 0x00: AIM_* */
    struct Entity *target;     /* 0x04 */
    AimAxis pitch;             /* 0x08 */
    AimAxis yaw;               /* 0x30 */
} AimJoint; /* 0x58 bytes */

/* ---- Spline paths ---- */

/* A cubic segment through the middle two of four key transforms (keys[1].pos to keys[2].pos):
 * point(t) = p0 + t * (c1 + t * (c2 + t * c3)), t in [0, 1]. */
typedef struct Spline {
    f32 max_speed;             /* 0x00 */
    f32 speed;                 /* 0x04: Entity_UpdateTrack writes throttle * max_speed (S04, S25) */
    f32 step;                  /* 0x08: distance Spline_Advance moves along the curve */
    f32 length;                /* 0x0c: arc length of the segment (Spline_MeasureLength) */
    f32 turn_prev;             /* 0x10: turn angle at keys[1] (Spline_TurnAngle) */
    f32 turn_next;             /* 0x14: turn angle at keys[2] */
    Vec3 tangent;              /* 0x18: tangent at keys[2] (Spline_Tangent) */
    Vec3 p0;                   /* 0x24: = keys[1].pos */
    Vec3 c1;                   /* 0x30: tangent at keys[1] */
    Vec3 c2;                   /* 0x3c */
    Vec3 c3;                   /* 0x48 */
    Transform keys[4];         /* 0x54: oldest first; Spline_PushKey shifts them down */
} Spline; /* 0x114 bytes */

/* An object moved along a Spline (S25's track code: SplineTrack_Update, Entity_StartTrack); Entity + 0x254. */
typedef struct SplineTrack {
    TrackState head;           /* 0x00: s25.h (path_id, flags TRACK_*, pc, label, locator, dir, target) */
    Spline spline;             /* 0x24 */
} SplineTrack;

/* ---- Camera ---- */

/* An entity's camera mounts (at Entity.ext + 0x20c). Entity_GetCamMount mode 2 uses front, 3 left, 4 right,
 * any other mode back; a mount is usable only when its CAM_MOUNT_* flag is set. */
#define CAM_MOUNT_LEFT 0x100u  /* mode 3: offset along -X, turned a quarter turn */
#define CAM_MOUNT_RIGHT 0x200u /* mode 4: offset along +X, turned a quarter turn the other way */
#define CAM_MOUNT_BACK 0x400u  /* other modes: offset along -Z */
#define CAM_MOUNT_FRONT 0x800u /* mode 2: offset along +Z, turned a half turn */

/* One camera mount: distance from the body and two 16-bit angles. */
typedef struct CamMount {
    f32 distance;
    s32 angle_a;               /* 0x04: about X (front/back) or Z (left/right) */
    s32 angle_b;               /* 0x08: about X, applied after the offset */
} CamMount; /* 0xc bytes */

/* The view angles of an entity's camera (CamMountSet.view). */
typedef struct CamView {
    u32 unknown_00;
    s32 angle_a;               /* 0x04: Entity_GetCamView returns it negated */
    s32 angle_b;               /* 0x08: Entity_GetCamView returns it negated */
} CamView;

typedef struct CamMountSet {
    u8 unknown_00[0x38];
    u32 has_view;              /* 0x38: 0 = view is not valid */
    CamView *view;             /* 0x3c */
    u8 unknown_40[0x8];
    u32 flags;                 /* 0x48: CAM_MOUNT_* */
    u8 unknown_4c[0x20];
    CamMount *left;            /* 0x6c: indexed by mount index */
    CamMount *right;           /* 0x70 */
    CamMount *back;            /* 0x74 */
    CamMount *front;           /* 0x78 */
} CamMountSet;

/* Camera modes of Viewport_UpdateCamera, by the followed entity's kind. */
#define CAM_ENTITY_KIND_A 10   /* Camera_UpdateKind10 */
#define CAM_ENTITY_KIND_B 11   /* Camera_UpdateKind11 */

/* Camera_UpdateKind10 / Kind11 / Default take a Transform by value: the caller copies one onto the stack (stack
 * words 0..11) and the callee uses it as its scratch camera transform. C cannot pass it in the registry, so its 12
 * floats are the cam_* parameters (cam_rRc = rot.row[R].c, cam_p* = pos). Copy them into a local Transform first
 * and use that; the original reads some of its words before writing them. Viewport_UpdateCamera passes an unset
 * local Transform: pass the words of a zeroed one. */

/* Quat_ToAxisAngle output: angle in ANGLE_FULL_TURN units, axis normalised. */
typedef struct AxisAngle {
    s32 angle;
    Vec3 axis;
} AxisAngle;

#endif
