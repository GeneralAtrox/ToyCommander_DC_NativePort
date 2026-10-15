/* S03: the kind-data words Entity_InitKinds and Unit_ResetById read and write, the unit body tails of kinds 10
 * to 12, and the weapon slot start values (included by s03.h). The kind data (Entity.ext) is the layers' data
 * copied one after another, so its words mean different things in different kinds; each macro says which
 * kinds it is for. x is the kind data (e->ext.base), u a UnitExt *, b a RigidBody *. */
#ifndef S03_SPAWN_H
#define S03_SPAWN_H

/* ---- Kind data read at spawn ---- */

/* Kind 2: the start position and rotation (passed to S07's 8c0624b6 with the body). */
#define ENTITY_EXT_START_POS(x) (*(Vec3 *)((u8 *)(x) + 0x00))
#define ENTITY_EXT_START_ROT(x) ((s32 *)((u8 *)(x) + 0x0c))       /* [3]: x, y, z */

/* Kind 3: the light's colour (copied to the Emitter's Light.color). */
#define ENTITY_EXT_LIGHT_COLOR(x) (*(ColorRgbF *)((u8 *)(x) + 0x5c))

/* Kinds 5 and up. */
#define ENTITY_EXT_MOVES(x) (*(s32 *)((u8 *)(x) + 0x18))          /* kind 5: 0 (and not animated) = static */
#define ENTITY_EXT_MESH_ID(x) (*(s32 *)((u8 *)(x) + 0x54))        /* kind 5: the mesh shown; 0 = none */
#define ENTITY_EXT_ANIMATED(x) (*(s32 *)((u8 *)(x) + 0x6c))       /* 0: no LibAnimCtrl (Entity_InitAnimCtrl) */
#define ENTITY_EXT_START_FRAME_FN(x) (*(s32 *)((u8 *)(x) + 0x7c)) /* kind 5: nonzero sets ENTITY_STATE_FRAME_FN */
#define ENTITY_EXT_START_BLOCKING(x) (*(s32 *)((u8 *)(x) + 0x80)) /* ... ENTITY_STATE_BLOCKING */
#define ENTITY_EXT_START_ACTIVE(x) (*(s32 *)((u8 *)(x) + 0x84))   /* ... ENTITY_STATE_ACTIVE */
#define ENTITY_EXT_START_FLAG_800000(x) (*(s32 *)((u8 *)(x) + 0x88)) /* ... ENTITY_STATE_FLAG_800000 */
#define ENTITY_EXT_MESH_WORDS(x) ((u32 *)((u8 *)(x) + 0xa4))      /* kind 5: [2], copied to MeshBody.words[1..2] */

/* Kinds 7 and up (the unit kinds too). The accel scale is stored in units of ACCEL_SCALE_UNIT. */
#define ENTITY_EXT_MASS(x) (*(f32 *)((u8 *)(x) + 0xc4))           /* copied to body->dyn.mass */
#define ENTITY_EXT_ACCEL_DIR_INIT(x) (*(Vec3 *)((u8 *)(x) + 0xc8)) /* accel_dir at spawn and reset */
#define ENTITY_EXT_ACCEL_SCALE_INIT(x) (*(f32 *)((u8 *)(x) + 0xd4)) /* accel_scale = this * ACCEL_SCALE_UNIT */
#define ENTITY_EXT_START_HELD(x) (*(s32 *)((u8 *)(x) + 0x104))    /* kind 7: nonzero sets RIGID_HELD */
#define ENTITY_EXT_START_ASLEEP(x) (*(s32 *)((u8 *)(x) + 0x108))  /* kind 7: RIGID_ASLEEP */
#define ENTITY_EXT_START_INVULNERABLE(x) (*(s32 *)((u8 *)(x) + 0x10c)) /* kind 7: ENTITY_STATE_INVULNERABLE */
#define ENTITY_EXT_VALUE_114_INIT(x) (*(u32 *)((u8 *)(x) + 0x110)) /* copied to value_114 */
#define ACCEL_SCALE_UNIT 0.0002f

/* The list link words without a field elsewhere (WORLD_LIST_K8 .. WORLD_LIST_K12). */
#define ENTITY_EXT_NEXT_K8(x) (*(Entity **)((u8 *)(x) + 0x134))
#define ENTITY_EXT_NEXT_K10(x) (*(Entity **)((u8 *)(x) + 0x2e0))
#define ENTITY_EXT_NEXT_K11(x) (*(Entity **)((u8 *)(x) + 0x2f0))
#define ENTITY_EXT_NEXT_K12(x) (*(Entity **)((u8 *)(x) + 0x2fc))

/* ---- Unit kind data (kind 9 and up) ----
 * Several words come in pairs: the spawn value, copied to the live word by Entity_InitKinds. */
#define UNIT_PLAYER_INDEX_INIT(u) (*(s32 *)((u8 *)(u) + 0x138))
#define UNIT_PLAYER_INDEX(u) (*(s32 *)((u8 *)(u) + 0x13c))       /* 0..3: g_viewports index, g_playerUnitMask bit */
#define UNIT_VALUE_150_INIT(u) (*(u32 *)((u8 *)(u) + 0x14c))     /* -> EntityExtB.value_150 */
#define UNIT_NO_RUMBLE_INIT(u) (*(u32 *)((u8 *)(u) + 0x154))     /* -> UnitExt.no_rumble */
#define UNIT_TRACK_THROTTLE_INIT(u) (*(f32 *)((u8 *)(u) + 0x164)) /* -> UnitExt.track_throttle */
#define UNIT_START_XF(u) (*(Transform *)((u8 *)(u) + 0x198))     /* body transform at spawn; also the last
                                                                  * safe pose (kind 10 updates it, righting uses it) */
#define UNIT_START_XF_B(u) (*(Transform *)((u8 *)(u) + 0x1c8))   /* a second copy */
#define UNIT_DEFAULT_ACCEL(u) (*(ZoneAccel *)((u8 *)(u) + 0x1f8)) /* accel_dir and accel_scale at spawn */
#define UNIT_DEF_ID(u) (*(s32 *)((u8 *)(u) + 0x208))             /* > 0: WORLD_UNIT_DEFS index + 1 */
#define UNIT_SLOT1_WEAPON(u) (*(s32 *)((u8 *)(u) + 0x23c))       /* > 0: slot 1's weapon with SLOT1_LOCKED */

/* Kind 10 (UnitBodyK10 is its body). */
#define UNIT_K10_BRAKING(u) (*(u32 *)((u8 *)(u) + 0x2c0))  /* cleared at spawn; Player_DriveK10 sets it while
                                                            * reversing against forward motion */
#define UNIT_K10_WORD_2C0(u) UNIT_K10_BRAKING(u)            /* old name */
#define UNIT_K10_DRIVE(u) (*(f32 *)((u8 *)(u) + 0x2c4))          /* x mass: UnitBodyK10.drive_force */
#define UNIT_K10_SPIN(u) (*(f32 *)((u8 *)(u) + 0x2c8))           /* x mass x extents: spin_inertia */
#define UNIT_K10_DRIVE_2D4(u) (*(f32 *)((u8 *)(u) + 0x2d4))      /* x drive x mass: drive_130 */
#define UNIT_K10_VALUE_2D8(u) (*(f32 *)((u8 *)(u) + 0x2d8))      /* copied to value_134 */

/* Kind 12 (UnitBodyK12 is its body); k12_speed_back and k12_speed_fwd (0x2f0, 0x2f4) are UnitExt fields. */
#define UNIT_K12_SPIN(u) (*(f32 *)((u8 *)(u) + 0x2e8))           /* x mass x extents: spin_inertia */
#define UNIT_K12_VALUE_2EC(u) (*(f32 *)((u8 *)(u) + 0x2ec))      /* x force: value_124 */
#define UNIT_K12_VALUE_2F8(u) (*(f32 *)((u8 *)(u) + 0x2f8))      /* x force: value_130 */

/* Body_InitK10Dynamics/K12Dynamics: the shape extents are model millimetres; the mass is scaled too. */
#define BODY_EXTENT_SCALE 0.001f
#define BODY_MASS_SCALE 1e-6f
#define BODY_K12_FORCE_SCALE 0.005f  /* kind 12: force = mass * BODY_MASS_SCALE * this */

/* Pre-step hooks without a name yet (RigidDynamics.pre_step). */
#define BODY_PRE_STEP_K10 Physics_StepK10  /* S12 */

/* ---- Unit bodies of kinds 10 to 12 (Entity.body; ENTITY_BODY_SIZE_K10 .. K12 bytes) ----
 * s04.h's BODY_* macros name some of the same words. */
typedef struct UnitBodyK10 {
    RigidBody rigid;         /* 0x000 */
    u32 unknown_118;
    f32 drive_force;         /* 0x11c: UNIT_K10_DRIVE x mass */
    u32 unknown_120;
    f32 spin_inertia;        /* 0x124: UNIT_K10_SPIN x (a^2 + b^2) x mass / 2 (s04.h's BODY_SPIN_RADIUS) */
    f32 drive_back;          /* 0x128: drive x k10_speed_back x mass (BODY_TILT_SCALE_BACK) */
    f32 drive_fwd;           /* 0x12c: drive x k10_speed_fwd x mass (BODY_TILT_SCALE_FWD) */
    f32 drive_130;           /* 0x130: drive x UNIT_K10_DRIVE_2D4 x mass */
    f32 value_134;           /* 0x134: UNIT_K10_VALUE_2D8 */
    f32 fwd_accel;           /* 0x138: BODY_FWD_ACCEL; cleared by Unit_ResetById */
    f32 value_13c;           /* 0x13c: cleared by Unit_ResetById */
    f32 turn_rate;           /* 0x140: BODY_TURN_RATE; cleared by Unit_ResetById */
} UnitBodyK10; /* 0x144 bytes */

typedef struct UnitBodyK11 {
    RigidBody rigid;         /* 0x000: S12's 8c03c864 sets up the rest */
    u8 unknown_118[0x8];
    f32 lift_gain;           /* 0x120: Body_InitK11Dynamics sets 0x120..0x13c (BODY_K11_*, s12.h) */
    f32 mass_scale;          /* 0x124 */
    f32 yaw_scale;           /* 0x128 */
    f32 pitch_scale;         /* 0x12c */
    f32 thrust_low;          /* 0x130 */
    f32 hover_thrust;        /* 0x134 */
    f32 thrust_high;         /* 0x138 */
    f32 thrust_boost;        /* 0x13c */
    f32 value_140;           /* 0x140: thrust; cleared by Unit_ResetById */
    f32 value_144;           /* 0x144: yaw torque; cleared by Unit_ResetById */
    f32 value_148;           /* 0x148: pitch torque; cleared by Unit_ResetById */
} UnitBodyK11; /* 0x14c bytes */

typedef struct UnitBodyK12 {
    RigidBody rigid;         /* 0x000 */
    u32 unknown_118;
    f32 force;               /* 0x11c: mass x BODY_MASS_SCALE x BODY_K12_FORCE_SCALE */
    f32 spin_inertia;        /* 0x120: UNIT_K12_SPIN x (a^2 + b^2) x mass x BODY_MASS_SCALE */
    f32 value_124;           /* 0x124: UNIT_K12_VALUE_2EC x force */
    f32 speed_back;          /* 0x128: k12_speed_back x force */
    f32 speed_fwd;           /* 0x12c: k12_speed_fwd x force */
    f32 value_130;           /* 0x130: UNIT_K12_VALUE_2F8 x force */
    f32 value_134;           /* 0x134: cleared by Unit_ResetById */
    f32 value_138;           /* 0x138: cleared by Unit_ResetById */
    f32 value_13c;           /* 0x13c: cleared by Unit_ResetById */
} UnitBodyK12; /* 0x140 bytes */

/* Entity.body of a unit, by kind (ENTITY_KIND 10, 11, 12). */
#define ENTITY_BODY_K10(e) ((UnitBodyK10 *)(e)->body)
#define ENTITY_BODY_K11(e) ((UnitBodyK11 *)(e)->body)
#define ENTITY_BODY_K12(e) ((UnitBodyK12 *)(e)->body)

/* Kind 5 and 6 bodies: a MeshNode and three words (ENTITY_BODY_SIZE_MESH). */
typedef struct MeshBody {
    MeshNode node;           /* 0x00: flags MESH_NODE_CULL, mesh World_GetMesh(ENTITY_EXT_MESH_ID) */
    u32 words[3];            /* 0x48: [1], [2] from ENTITY_EXT_MESH_WORDS */
} MeshBody; /* 0x54 bytes */

/* ---- Weapon slot start values ----
 * WeaponSlot's first 0x10 bytes (WeaponSlot.unknown_00): the spawn weapon, level and ammo, then the weapon in
 * the slot. Entity_InitKinds and Unit_ResetById copy level and ammo from here (ammo of slots 1..3 at most
 * WEAPON_AMMO_MAX) and set WeaponSlot.enabled to WORLD_WEAPON_DEFS[weapon - 1]. */
typedef struct WeaponSlotInit {
    s32 weapon;              /* 0x00: weapon id at spawn; <= 0 = empty */
    s32 level;               /* 0x04 */
    s32 ammo;                /* 0x08 */
    s32 current;             /* 0x0c: the weapon id in the slot */
} WeaponSlotInit;

#define WEAPON_SLOT_INIT(s) ((WeaponSlotInit *)(s))   /* s: a WeaponSlot * */

#endif
