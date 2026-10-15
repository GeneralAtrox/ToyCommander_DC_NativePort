/* S04: rate counters and aim nodes, joint poses, entity links and animation, unit wheels, treads, tilt and
 * per-kind frame updates. s04.h comes after s15.h and s10.h but before s11.h and s29.h: AimNode, AimJoint,
 * Entity and RigidBody are used by pointer (struct tags) or inside macros here. */
struct AimNode;
#ifndef S04_H
#define S04_H

/* ---- Rate counters ----
 * A value that grows by rate units per 1000 ticks of g_gameTime. RateCounter_Take returns the whole units
 * gained since the last take (the fraction stays in accum). */
#define RATE_TICKS 1000              /* accum is in 1/RATE_TICKS units */
#define RATE_ACCUM_START 500         /* RateCounter_Start: rounds the first take to nearest */

typedef struct RateCounter {
    s32 rate;                        /* 0x00: units per RATE_TICKS ticks; signed */
    s32 accum;                       /* 0x04: 1/RATE_TICKS units not yet taken */
    u32 last_time;                   /* 0x08: g_gameTime of the last update */
} RateCounter; /* 0xc bytes */

/* S11's AimNode (0x14 bytes) is a RateCounter followed by two 16-bit angles (in 32-bit words):
 *   0x00 AimNode.rate (rate = turn speed toward the target, sign = direction)
 *   0x0c AimNode.current: the current angle (AimNode_Step moves it and returns it)
 *   0x10 AimNode.target: the target angle (AimNode_SetTarget sets it)
 * The macros below are older spellings of those fields. */
#define AIM_NODE_RATE(n) ((RateCounter *)(n))
#define AIM_NODE_CURRENT(n) ((n)->current)
#define AIM_NODE_TARGET(n) ((n)->target)

/* ---- Joint poses ----
 * Entity_GetJointPoses returns the pose array of an animated entity: [0] is the whole-model pose,
 * [1 + i] the pose of joint i (the joint indices of AimAxis.pivot_point, UnitWheelDef.joint, ...). */
typedef struct JointPose {
    Vec3 pos;                        /* 0x00 */
    s16 rot_x;                       /* 0x0c: 16-bit angles (ANGLE_FULL_TURN = 0x10000) */
    s16 rot_y;                       /* 0x0e */
    s16 rot_z;                       /* 0x10 */
    s16 unknown_12;                  /* 0x12: copied with the angles */
    f32 scale;                       /* 0x14: 1.0f when reset */
} JointPose; /* 0x18 bytes */

/* Entity.state_flags bits that say where the poses are (Entity_GetJointPoses). 0x2000 (s10.h's
 * ENTITY_STATE_BEAMS) also means "poses at body word 0x38" there. */
#define ENTITY_STATE_POSE_ANIM 0x00000800u   /* poses inside the animation at body word 0x38 (+0x44, +8) */
#define ENTITY_STATE_POSE_DIRECT 0x00001000u /* body word 0x38 is the pose array */
#define ENTITY_STATE_POSE_STATIC 0x00002000u /* as POSE_DIRECT; Entity_UpdateAnim then calls S03's 8c050b6c */

/* RigidBody word 0x38 (S10's BODY_CONTROL): the animation state. Its Vec3 at 0x28 is the root motion of
 * the last Entity_AdvanceAnim, its word 0x44 the animation's pose block (poses at +8). */
#define ANIM_ROOT_MOTION(a) ((Vec3 *)((u8 *)(a) + 0x28))

/* ---- Animation events ----
 * Entity_AdvanceAnim sets g_animEventEntity and g_animEventHandler (S10's 8c0103c4) around S07's
 * 8c05078c(body, time); S32's 8c05034c calls the handler for each event word triple it passes. */
typedef void (*AnimEventFn)(s32 code, u32 arg1, u32 arg2);

/* Kind data words of an animated entity (EntityExtBase), not declared by S29 yet. */
#define ENTITY_EXT_ANIM_RESULT(x) (*(u32 *)((u8 *)(x) + 0x70))  /* Entity_AdvanceAnim's result; bit 1: anim ended */
#define ENTITY_EXT_ANIM_CURRENT(x) (*(s32 *)((u8 *)(x) + 0x74)) /* > 0: the animation playing */
#define ENTITY_EXT_ANIM_QUEUED(x) (*(s32 *)((u8 *)(x) + 0x78))  /* > 0: started when the current one ends */
#define ANIM_RESULT_ENDED 0x2u

/* ---- Entity links (Entity words S29 has not declared) ----
 * s26.h's ENTITY_LINK (0x98) with ENTITY_STATE_LINKED: follow that entity's centre each frame. */
#define ENTITY_AIM_JOINT_COUNT(e) (*(s32 *)((u8 *)(e) + 0x88))
#define ENTITY_AIM_JOINTS(e) (*(AimJoint ***)((u8 *)(e) + 0x8c))
#define ENTITY_CARRIER(e) (*(Entity **)((u8 *)(e) + 0x90))          /* with ENTITY_STATE_CARRIED */
#define ENTITY_CARRIER_BODY(e) (*(RigidBody **)((u8 *)(e) + 0x94))  /* its rotation is copied each frame */
#define ENTITY_SNAP_ROT_FROM(e) (*(Entity **)((u8 *)(e) + 0x9c))    /* with ENTITY_STATE_SNAP_ROT */
#define ENTITY_SNAP_POS_FROM(e) (*(Entity **)((u8 *)(e) + 0xa0))    /* with ENTITY_STATE_SNAP_POS */
#define ENTITY_KIND_FN(e) (*(EntityFrameFn *)((u8 *)(e) + 0x114))  /* per-kind frame function (Entity_FrameKind*) */

#define ENTITY_STATE_STEERED 0x00000080u      /* (s29.h: HALTED_A) moved by steering and throttle */
#define ENTITY_STATE_HOLD_TILT 0x00020000u    /* tilt and roll nodes only step, no new targets */
#define ENTITY_STATE_CARRIED 0x00400000u      /* Entity_SetCarrier: moves with ENTITY_CARRIER */
#define ENTITY_STATE_SNAP_POS 0x02000000u     /* once: move to ENTITY_SNAP_POS_FROM's centre */
#define ENTITY_STATE_SNAP_ROT 0x04000000u     /* once: copy ENTITY_SNAP_ROT_FROM's rotation */

/* Entity.event_flags bits set by S04 (s29.h has ENTITY_EVENT_MOVED 0x01). */
#define ENTITY_EVENT_DRIVEN 0x02u     /* moved by root motion or a track this frame */
#define ENTITY_EVENT_ANIMATING 0x04u  /* an animation is playing */
#define ENTITY_EVENT_LINK_MOVED 0x20u /* placed by a link (carrier, follow, snap) */
#define ENTITY_EVENT_POSE 0x40u       /* a joint angle changed (aim joints) */
#define ENTITY_EVENT_ROT_SNAPPED 0x80u

/* Entity_SetCarrier: carried entities are kinds 7..8; a carrier has kind >= 2. */
#define CARRY_KIND_MIN 7
#define CARRY_KIND_MAX 8
#define CARRIER_KIND_MIN 2

/* ---- Unit motion data (UnitExt words S06 has not declared; u is a UnitExt *) ----
 * s26.h's ENTITY_EXT_F15C is the steering input (-1..1), ENTITY_EXT_F160 the pitch input.
 * s25.h's UNIT_TRACK_THROTTLE (0x168) and UNIT_TRACK_RAMP_TICKS (0x16c) feed UnitExt.throttle. */
#define UNIT_TRACK_RAMP_TICKS_DOWN(u) (*(s32 *)((u8 *)(u) + 0x170)) /* ramp ticks when |throttle| grows */
#define UNIT_CONTROLLED(u) (*(s32 *)((u8 *)(u) + 0x144)) /* s06.h's meter_shown: > 0 = inputs come from a controller; 0 = track */
#define UNIT_KIND6_TIMER(u) (*(u32 *)((u8 *)(u) + 0xd0))  /* kind 6: g_gameTime deadline; -1 = frozen */
#define UNIT_KIND6_TIMED(u) (*(s32 *)((u8 *)(u) + 0xcc))  /* kind 6: > 0 = the deadline clears */
#define UNIT_WHEEL_DRIVE_MASK(u) (*(u32 *)((u8 *)(u) + 0x214)) /* bit i: wheel i on the ground (UnitExt.beam_mask) */
/* Kind-specific words after EntityExtB.next (0x2bc). */
#define UNIT_ROLL_NODE(u) ((AimNode *)((u8 *)(u) + 0x2c0))  /* kinds 11, 12: body roll (pose[1].rot_z) */
#define UNIT_TILT_NODE(u) ((AimNode *)((u8 *)(u) + 0x2d4))  /* kind 12: body pitch (pose[1].rot_x) */
#define UNIT_K10_SPEED_BACK(u) (*(f32 *)((u8 *)(u) + 0x2cc)) /* kind 10: track speed at throttle -1 */
#define UNIT_K10_SPEED_FWD(u) (*(f32 *)((u8 *)(u) + 0x2d0))  /* kind 10: track speed at throttle 1 */
#define UNIT_K11_SPEED(u) (*(f32 *)((u8 *)(u) + 0x2e0))      /* kind 11: track speed at throttle 1 */
#define UNIT_K12_SPEED_BACK(u) (*(f32 *)((u8 *)(u) + 0x2f0))
#define UNIT_K12_SPEED_FWD(u) (*(f32 *)((u8 *)(u) + 0x2f4))

/* RigidBody words past RigidBody.flags (0x114) that S29 has not declared (units only). On kind 10 bodies they are
 * UnitBodyK10's (s03_spawn.h) spin_inertia, drive_back and drive_fwd. */
#define BODY_SPIN_RADIUS(b) (*(f32 *)((u8 *)(b) + 0x124))   /* kind 10 treads: divides BODY_TURN_RATE */
#define BODY_TILT_SCALE_BACK(b) (*(f32 *)((u8 *)(b) + 0x128)) /* drive x k10_speed_back x mass */
#define BODY_TILT_SCALE_FWD(b) (*(f32 *)((u8 *)(b) + 0x12c))  /* drive x k10_speed_fwd x mass */
#define BODY_FWD_ACCEL(b) (*(f32 *)((u8 *)(b) + 0x138))     /* sign picks the tilt scale */
#define BODY_TURN_RATE(b) (*(f32 *)((u8 *)(b) + 0x140))     /* kind 10 treads */

/* ---- Unit rig: the UnitDef and UnitSlots (s15.h) fields S04 reads ----
 * UNIT_RIG_DEF(u) / UNIT_RIG(u) view the same objects as S15's UNIT_DEF / UNIT_SLOTS and S10's UNIT_FX_DEF /
 * UNIT_FX (u is a UnitExt *). Joint numbers index the pose array as poses[1 + joint]. */

/* A steered wheel: its rot_y turns with the steering input. */
typedef struct UnitSteerJoint {
    s32 joint;                       /* 0x00 */
    s32 angle_neg;                   /* 0x04: angle at steering -1 */
    s32 angle_pos;                   /* 0x08: angle at steering +1 (negated) */
} UnitSteerJoint; /* 0xc bytes */

/* A rolling wheel: its rot_x spins with the forward speed. */
typedef struct UnitWheelDef {
    s32 joint;                       /* 0x00: -1 = none */
    f32 radius;                      /* 0x04: <= 0 = not spun */
    s32 body_point;                  /* 0x08: body point index of the ground test point; -1 = none */
} UnitWheelDef; /* 0xc bytes */

/* A gun pitch joint (rot_x) driven by the pitch input. */
typedef struct UnitGunPitchDef {
    s32 joint;                       /* 0x00 */
    s32 angle_pos;                   /* 0x04: target (negated) for input > 0 */
    s32 angle_neg;                   /* 0x08: target (negated) for input < 0 */
    s32 speed;                       /* 0x0c: turn speed at full input */
} UnitGunPitchDef; /* 0x10 bytes */

#define UNIT_DEF_TREADS 0x00040000u  /* UnitRigDef.flags: tread textures scroll (s10.h: UNIT_DEF_COPY_VALUES) */

/* S04's names for S15's UnitDef and UnitSlots (s15.h), which hold the same fields under the same names:
 * steer, wheels, spin_x/y/z, gun_pitch, tread_rates / tread_uv. */
typedef UnitDef UnitRigDef;

/* A rolling wheel's node: an AimNode that coasts to a stop over WHEEL_COAST_TICKS when not driven. */
#define WHEEL_COAST_TICKS 5000u
typedef struct WheelSpin {
    RateCounter rate;                /* 0x00: an AimNode (s11.h) up to 0x14: pass (struct AimNode *)wheel */
    u32 angle;                       /* 0x0c: AimNode.current, the current angle */
    u32 target;                      /* 0x10: AimNode.target, the target angle */
    u32 coast_start;                 /* 0x14: g_gameTime when coasting began; 0 = driven */
    s32 coast_speed;                 /* 0x18: the speed when coasting began */
} WheelSpin; /* 0x1c bytes */

typedef UnitSlots UnitRig;

#define UNIT_RIG_DEF(u) ((UnitRigDef *)UNIT_DEF(u))
#define UNIT_RIG(u) ((UnitRig *)UNIT_SLOTS(u))

#define SPIN_SPEED_UNCONTROLLED 200000 /* Unit_SpinRotors: turn speed when UNIT_CONTROLLED <= 0 */

#endif
