/* S12: vehicle physics and control of the driven units (kinds 10, 11, 12), the physics substep loop, meter
 * counters, motor sounds, entity halt/resume, and a few matrix helpers. */
#ifndef S12_H
#define S12_H

/* s12.h is the last header in types.h: it may use every type. */

/* ---- Unit kinds driven here (Entity.desc kind word) ----
 * 10: tracked/wheeled ground unit (UnitBodyK10), 11: hovering/flying unit (UnitBodyK11), 12: boat-like unit
 * (UnitBodyK12). Units_ControlListB dispatches on these. */
#define UNIT_KIND_K10 10
#define UNIT_KIND_K11 11
#define UNIT_KIND_K12 12

/* Entity.state_flags: the unit is tipped over and Unit_StepK10Physics / Unit_StepK11Physics move it back to its
 * last safe pose (UNIT_START_XF, s03_spawn.h) once UNIT_RIGHTING_DEADLINE has passed or the body is still. */
#define ENTITY_STATE_RIGHTING 0x00000100u

/* Unit_StepK10Physics: the body counts as still after more than this many RigidBody.still_frames. */
#define UNIT_RIGHTING_STILL_FRAMES 250
/* Delay from tipping over to the righting move (Unit_ApplyK11Thrust sets the deadline this far ahead). */
#define UNIT_RIGHTING_DELAY_TICKS 1000u

/* ---- UnitExt words not declared by S06 (ENTITY_UNIT(e) gives the UnitExt) ----
 * The wheel contacts (bit i = wheel i on the ground) are UnitExt.beam_mask / UNIT_WHEEL_CONTACTS (s14.h); the
 * body contacts are UNIT_BODY_CONTACTS (s14.h). Kind 10 saves its safe pose when all four wheels are down,
 * there are no body contacts and it is upright: UNIT_START_XF and UNIT_START_XF_B get the body transform and
 * UNIT_DEFAULT_ACCEL gets ENTITY_EXT_ACCEL (s10.h). */
#define UNIT_RIGHTING_DEADLINE(u) (*(u32 *)((u8 *)(u) + 0x21c)) /* g_gameTime when righting may start */

/* UNIT_BODY_CONTACTS bits: body points 2..4 touching = tipped; points 0..1 = on its side when not upright. */
#define UNIT_BODY_CONTACTS_TIPPED 0x1cu
#define UNIT_BODY_CONTACTS_SIDE 0x03u
#define UNIT_BODY_CONTACTS_ALL 0x1fu

/* ---- Meter counters ----
 * S06's MeterAnim (fuel_meter) is really an integer counter moving toward a target at a rate per 1000 ticks.
 * Its fields are misnamed (requested): read them as
 *   duration   = accum:     1/1000 units not yet taken (MeterAnim_Restart sets METER_ACCUM_START)
 *   start_time = last_time: g_gameTime of the last update
 *   delta      = rate:      units per METER_RATE_TICKS ticks, signed (0 = stopped)
 *   from       = value:     the current value (MeterAnim_Step returns it)
 *   to         = target:    MeterAnim_Step stops at it and clears the rate */
#define METER_RATE_TICKS 1000
#define METER_ACCUM_START 500

/* Unit_UpdateFuel: the fuel drains at this rate while the unit moves; the meter's value is UnitExt.fuel. */
#define UNIT_FUEL_BURN_RATE 50
/* The low-fuel beep (sound UNIT_SOUND_LOW_FUEL) plays up to this many times, PLAYER_LOW_FUEL_BEEP_TICKS apart. */
#define UNIT_SOUND_LOW_FUEL 0x40000002
#define PLAYER_LOW_FUEL_BEEPS 3
#define PLAYER_LOW_FUEL_BEEP_TICKS 1000u
/* Player (S29's Viewport) words of the low-fuel warning. */
#define PLAYER_LOW_FUEL_START(p) (*(u32 *)((u8 *)(p) + 0x228)) /* g_gameTime the warning began; 0 = off */
#define PLAYER_LOW_FUEL_BEEP_COUNT(p) (*(s32 *)((u8 *)(p) + 0x22c))

/* ---- Unit sounds ----
 * UnitDef words (S15's UnitDef.unknown_50) and UnitSlots words (unknown_2c) used by the motor and turn sounds.
 * The flags are S03's UNIT_DEF_SLOT_2C (motor sound) and UNIT_DEF_SLOT_30 (turn sound); the engine flag is
 * S10's UNIT_DEF_ENGINE_FX. The sound id pointers point at an s32 sound id; <= 0 = none. */
#define UNIT_DEF_MOTOR_SOUND(d) (*(const s32 **)((const u8 *)(d) + 0x54)) /* with UNIT_DEF_SLOT_2C */
#define UNIT_DEF_TURN_SOUND(d) (*(const s32 **)((const u8 *)(d) + 0x5c))  /* with UNIT_DEF_SLOT_30 */
#define UNIT_SLOTS_MOTOR_SOUND(s) (*(s32 **)((u8 *)(s) + 0x2c)) /* -> sound handle; 0 = not playing */
#define UNIT_SLOTS_TURN_SOUND(s) (*(s32 **)((u8 *)(s) + 0x30))  /* -> sound handle; 0 = not playing */

/* ---- Pose mixer view ----
 * With ENTITY_STATE_POSE_STATIC the body's control word (RigidBody.control) is an SDK LibPoseMixer (sdk_lib.h,
 * 0x147c bytes). Unit_UpdateK10PoseWeights and the turn sound read and write its six blend weights:
 *   weights[0], [1]: forward speed above / below a band (scaled by the roll)
 *   weights[2], [3]: turning one way / the other (S11's steering floats at +0x146c, +0x1470); kept <= 1
 *   weights[4]: moving forward (scaled by the roll)    weights[5]: moving backward
 * Each frame they decay (scaled by literals) and grow with the body's motion. */
#define POSE_MIX_WEIGHT_COUNT 6
typedef struct UnitPoseMix {
    u8 unknown_0000[0x1464];
    f32 weights[POSE_MIX_WEIGHT_COUNT]; /* 0x1464 */
} UnitPoseMix; /* 0x147c bytes */
#define UNIT_POSE_MIX(body) ((UnitPoseMix *)(body)->control)  /* body: a RigidBody */

/* ---- Kind 11 body (S03's UnitBodyK11 has 0x118..0x13f as unknown_118) ----
 * Body_InitK11Dynamics sets these from the UnitExt words 0x2d4..0x2e4 (UNIT_K11_*) and s = mass x a literal:
 *   value_140 is the thrust (Body_SetK11Thrust), value_144 the yaw torque, value_148 the pitch torque. */
#define BODY_K11_LIFT_GAIN(b) (*(f32 *)((u8 *)(b) + 0x120))   /* -(s^2 x mass_scale x k) / hover_thrust */
#define BODY_K11_MASS_SCALE(b) (*(f32 *)((u8 *)(b) + 0x124))  /* s x a literal */
#define BODY_K11_YAW_SCALE(b) (*(f32 *)((u8 *)(b) + 0x128))   /* UNIT_K11_YAW x (x^2 + y^2) x s */
#define BODY_K11_PITCH_SCALE(b) (*(f32 *)((u8 *)(b) + 0x12c)) /* UNIT_K11_PITCH x (x^2 + z^2) x s */
#define BODY_K11_THRUST_LOW(b) (*(f32 *)((u8 *)(b) + 0x130))  /* UNIT_K11_THRUST_LOW x s: thrust at mid throttle */
#define BODY_K11_HOVER_THRUST(b) (*(f32 *)((u8 *)(b) + 0x134)) /* (low + high) x a literal */
#define BODY_K11_THRUST_HIGH(b) (*(f32 *)((u8 *)(b) + 0x138)) /* k11_speed x s: thrust at full throttle */
#define BODY_K11_THRUST_BOOST(b) (*(f32 *)((u8 *)(b) + 0x13c)) /* UNIT_K11_BOOST x s: with bonus time */
/* UnitExt words read by Body_InitK11Dynamics (k11_speed at 0x2e0 is declared by S06). */
#define UNIT_K11_YAW(u) (*(f32 *)((u8 *)(u) + 0x2d4))
#define UNIT_K11_PITCH(u) (*(f32 *)((u8 *)(u) + 0x2d8))
#define UNIT_K11_THRUST_LOW(u) (*(f32 *)((u8 *)(u) + 0x2dc))
#define UNIT_K11_BOOST(u) (*(f32 *)((u8 *)(u) + 0x2e4))

/* Pre-step hook owner: RigidDynamics.unknown_88 is the owning Entity (requested from S29 as `owner`). */
#define RIGID_DYN_OWNER(dyn) ((Entity *)(uintptr_t)(dyn)->unknown_88)

#endif
