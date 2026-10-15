/* S14: player controls (sticks, pedals, firing, items, camera keys), pad rumble, unit wheel/body contacts and
 * point-in-body grid queries, throttle ramps, and a few script and math helpers. */
#ifndef S14_H
#define S14_H

/* s14.h comes after s04.h and before s29.h in types.h: Entity, RigidBody and Viewport are used only by pointer
 * or inside macros here. */

/* ---- Pad rumble ----
 * One RumblePort per controller (g_rumblePorts[Viewport.port]). Rumble_DetectPorts finds the first vibration
 * unit of each controller (maple ports 1/2, 7/8, 13/14, 19/20) or sets RUMBLE_PORT_NONE. Rumble_Start keeps
 * a request only when its priority is >= the running one's; while g_rumbleDelay is nonzero, start_time is
 * pushed back by it and Rumble_Update starts the vibration later. Rumble_Update clears priority once
 * start_time + duration has passed. */
#define RUMBLE_PORT_COUNT 4
#define RUMBLE_PORT_NONE (-1)
#define RUMBLE_PRESET_COUNT 8
#define RUMBLE_VIB_UNIT 1            /* PDS_VIBPARAM.unit Rumble_Start uses */

typedef struct RumblePort {
    s32 port;                /* 0x00: maple port/unit for pdVibMx*; RUMBLE_PORT_NONE = no vibration unit */
    s32 priority;            /* 0x04: of the running request; 0 = idle */
    u32 duration;            /* 0x08: ticks */
    u32 start_time;          /* 0x0c: g_gameTime (+ g_rumbleDelay) */
    PDS_VIBPARAM param;      /* 0x10: given to pdVibMxStart */
} RumblePort; /* 0x18 bytes */

/* g_rumblePresets: Rumble_StartPreset copies one into the port. */
typedef struct RumblePreset {
    PDS_VIBPARAM param;      /* 0x00 */
    u32 duration;            /* 0x08: ticks */
} RumblePreset; /* 0xc bytes */

/* Unit_RumbleBonusTime: the rumble lasts the bonus ticks, at most this long. */
#define RUMBLE_BONUS_MAX_TICKS 5000

/* ---- Input ----
 * g_inputPresetKind (S09) bits. */
#define INPUT_PRESET_ANALOG 0x1u          /* driving and firing use the analog triggers */
#define INPUT_PRESET_SWAP_TRIGGERS 0x2u   /* the triggers' roles are swapped */

/* InputMap action bits (VIEWPORT_INPUT_MAP, s09.h: held / pressed). S23 owns INPUT_ACTION_PAUSE. */
#define INPUT_ACTION_CAMERA_1 0x00000400u   /* held alone and pressed: camera class 1..4 (EntityExtB.cam_mode) */
#define INPUT_ACTION_CAMERA_2 0x00000800u
#define INPUT_ACTION_CAMERA_3 0x00001000u
#define INPUT_ACTION_CAMERA_4 0x00002000u
#define INPUT_ACTION_ACCEL 0x00004000u      /* digital: accelerate */
#define INPUT_ACTION_CYCLE 0x00008000u      /* pressed: next weapon (armed) or next item (unarmed) */
#define INPUT_ACTION_REVERSE 0x00010000u    /* digital: brake / reverse */
#define INPUT_ACTION_SWITCH_UNIT 0x00020000u /* pressed while parked: Viewport_Update picks another unit */
#define INPUT_ACTION_SECONDARY 0x00040000u  /* pressed: fire the selected weapon; unarmed: load an item */
#define INPUT_ACTION_MAIN 0x00080000u       /* held: fire weapon slot 0; unarmed: unload an item */

/* Analog trigger thresholds are literals; a trigger counts once per press through VIEWPORT_TRIGGER_LATCH. */
#define TRIGGER_LATCH_A 0x1u        /* PadSlot.trigger is down */
#define TRIGGER_LATCH_B 0x2u        /* PadSlot.trigger_b is down */

/* Viewport (Player) words S29 has not declared (0x218 and 0x220 are s09.h's, 0x228/0x22c s12.h's). */
#define VIEWPORT_TRIGGER_LATCH(vp) (*(u32 *)((u8 *)(vp) + 0x21c)) /* TRIGGER_LATCH_* */
#define VIEWPORT_HALT_TIME(vp) (*(u32 *)((u8 *)(vp) + 0x224))   /* g_gameTime the unit was seen halted; 0 = not */
#define VIEWPORT_FIRE_START(vp) (*(u32 *)((u8 *)(vp) + 0x230))  /* g_gameTime main fire was pressed; 0 = up */
#define VIEWPORT_LAST_SHOT(vp) (*(u32 *)((u8 *)(vp) + 0x234))   /* g_gameTime of the last main shot */
#define VIEWPORT_LAST_LAUNCH(vp) (*(u32 *)((u8 *)(vp) + 0x238)) /* g_gameTime of the last secondary fire */

/* Players_UpdateControls sets Viewport.value_08 to 1 when the unit is halted, or parked (upright, no drive,
 * nearly still, all wheels down): only then may INPUT_ACTION_SWITCH_UNIT switch. A halted unit is switched
 * after PLAYER_HALT_SWITCH_TICKS. */
#define PLAYER_HALT_SWITCH_TICKS 3500u
/* Player_FireSecondary: minimum ticks between shots (weapon slot 1 / the others). */
#define PLAYER_LAUNCH_DELAY_SLOT1 150u
#define PLAYER_LAUNCH_DELAY 500u
/* Players_UpdateControls: a unit counts as upright with its up axis this close to the
 * gravity axis, per kind (65536 = full turn). Player_DriveK11 lands within UNIT_LANDING_ANGLE_K11. */
#define UNIT_UPRIGHT_ANGLE_K10 12000
#define UNIT_UPRIGHT_ANGLE_K11 10000
#define UNIT_UPRIGHT_ANGLE_K12 5000
#define UNIT_LANDING_ANGLE_K11 5000

/* ---- Unit inputs and contacts (UnitExt words S06 has not declared) ---- */
#define UNIT_STEER_INPUT(u) (*(f32 *)((u8 *)(u) + 0x15c))  /* -1..1, from the stick x (EntityExtB.value_15c) */
#define UNIT_PITCH_INPUT(u) (*(f32 *)((u8 *)(u) + 0x160))  /* -1..1, from the stick y (EntityExtB.value_160) */
#define UNIT_WHEEL_CONTACTS(u) (*(u32 *)((u8 *)(u) + 0x214)) /* bit i: wheel i touches (UnitExt.beam_mask) */
#define UNIT_BODY_CONTACTS(u) (*(u32 *)((u8 *)(u) + 0x218))  /* bit i: UNIT_DEF_BODY_POINTS[i] touches */
/* Kind 10's S03 word UNIT_K10_WORD_2C0 is the braking flag: set while reversing against forward motion. */

/* ---- UnitDef words (S15's UnitDef.unknown_50 / unknown_88) ---- */
#define UNIT_DEF_HAS_ACTION_SOUND 0x00008u    /* UnitDef.flags: UNIT_DEF_ACTION_SOUND is set */
#define UNIT_DEF_HAS_BODY_POINTS 0x00020u     /* UnitDef.flags: UNIT_DEF_BODY_POINTS is set */
#define UNIT_DEF_HAS_LAUNCH_POINTS 0x08000u   /* UnitDef.flags: UNIT_DEF_LAUNCH_POINTS is set */
#define UNIT_BODY_POINT_COUNT 5
#define UNIT_POINT_NONE (-1)                  /* a body point index that is not used */
#define UNIT_DEF_ACTION_SOUND(d) (*(const s32 **)((const u8 *)(d) + 0x58)) /* -> sound id (take-off/landing) */
#define UNIT_DEF_BODY_POINTS(d) (*(const s32 **)((const u8 *)(d) + 0x60))  /* [UNIT_BODY_POINT_COUNT] points */

/* Body points secondary weapons launch from (UnitDef word 0x88). */
typedef struct UnitLaunchPoints {
    s32 projectile;          /* 0x00: weapon slot 2 */
    s32 mine;                /* 0x04: weapon slot 3 */
} UnitLaunchPoints;
#define UNIT_DEF_LAUNCH_POINTS(d) (*(const UnitLaunchPoints **)((const u8 *)(d) + 0x88))

/* ---- Carried items (a unit with UNIT_DEF_UNARMED keeps entities in its HUD slots) ---- */
#define UNIT_SLOTS_ITEM_COUNT(s) (*(s32 *)((u8 *)(s) + 0x1c)) /* UnitSlots.unknown_1c: items held */
#define UNIT_SLOT_NONE (-1)                                  /* UnitSlots.selected when empty */
#define ENTITY_EXT_IN_SLOT(x) (*(u32 *)((u8 *)(x) + 0x118))  /* an item's ext: 1 = held in a slot */
/* HudSlotIcons words past S15's 0x10 (sound ids; <= 0 = none). Unit_UnloadItem tests LOAD_SOUND but plays
 * UNLOAD_SOUND. */
#define HUD_SLOT_LOAD_SOUND(h) (*(s32 *)((u8 *)(h) + 0x10))
#define HUD_SLOT_UNLOAD_SOUND(h) (*(s32 *)((u8 *)(h) + 0x14))
#define HUD_SLOT_FAIL_SOUND(h) (*(s32 *)((u8 *)(h) + 0x18))  /* slots full, or the unload failed */

/* ---- Weapons ---- */
/* WeaponDef.unknown_38: fire rates of levels 1..3, each present when its flag is set. */
#define WEAPON_DEF_FIRE_RATE_1 0x00000400u
#define WEAPON_DEF_FIRE_RATE_2 0x00000800u
#define WEAPON_DEF_FIRE_RATE_3 0x00001000u
#define WEAPON_DEF_FIRE_RATES(d) ((const struct WeaponFireRate *const *)((const u8 *)(d) + 0x38)) /* [level-1] */

/* Held main fire: after `delay` ticks the shot period goes from period_start to period_end over ramp_ticks
 * (Math_LerpProgress); before that it is period_start. */
typedef struct WeaponFireRate {
    s32 delay;               /* 0x00 */
    s32 period_start;        /* 0x04: ticks between shots */
    s32 ramp_ticks;          /* 0x08 */
    s32 period_end;          /* 0x0c */
} WeaponFireRate;

#define UNIT_SOUND_WEAPON_CYCLE 0x40000003  /* Player_CycleWeapon */
#define UNIT_SOUND_LAUNCH_BLOCKED 0x40000006 /* Player_FireSecondary: the mine point is inside another body */

#endif
