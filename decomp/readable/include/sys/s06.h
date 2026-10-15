/* S06: pickups applied to a unit (weapon levels, ammo, fuel, health, bonus time), the pad cheat-code input,
 * and ramped values (a value that moves towards a target between two limits).
 * Entity is S29's (s29.h comes later in types.h): this header uses it by pointer; the macros below expand
 * where they are used, so they may name S29's types. */
#ifndef S06_H
#define S06_H

struct Entity;

/* ---- Game time ----
 * g_gameTime (names/S06.json) is the game clock in ticks; timers store a start or end tick from it. */

/* ---- Pad input ---- */

/* Pad button bits (PadState.pressed). */
#define PAD_B 0x002u
#define PAD_A 0x004u
#define PAD_Y 0x200u
#define PAD_X 0x400u

/* The input state of one pad: S09's 0x30-byte PadSlot (s09.h). S06 reads pressed (PAD_* bits pressed this
 * frame, 0 = none) and trigger (analog, 0..1; the cheat input is read while it is > 0.2). */
typedef struct PadSlot PadState;

/* A human player: S29's Viewport (s29_world.h). The unit the player controls is Viewport.followed (0x84);
 * attacker (0x90) is the last entity that damaged it (Unit_NotifyAttacker); pad 0x210, port 0x214 (rumble). */
typedef struct Viewport Player;

/* ---- Ramped values ---- */

/* A value moving towards target at rate per tick, kept between min and max (-1..1). */
typedef struct RampedValue {
    f32 min;                 /* 0x00: >= -1 */
    f32 max;                 /* 0x04: <= 1 */
    f32 value;               /* 0x08 */
    f32 target;              /* 0x0c */
    f32 rate;                /* 0x10: 1 / duration, negative when value > target */
    s32 duration;            /* 0x14: ticks */
    u32 start_time;          /* 0x18: g_gameTime when last started or changed */
} RampedValue; /* 0x1c bytes */

#define RAMP_LIMIT 1.0f      /* Ramp_SetMax clamps to RAMP_LIMIT, Ramp_SetMin to -RAMP_LIMIT */

/* ---- Units ---- */

#define WEAPON_SLOT_COUNT 4  /* slot 0: main weapon; slots 1..3: weapons with ammo */
#define WEAPON_LEVEL_MAX 3
#define WEAPON_AMMO_MAX 99

typedef struct WeaponSlot {
    s32 init_weapon;         /* 0x00: spawn weapon id; <= 0 empty (s03_spawn.h's WeaponSlotInit) */
    s32 init_level;          /* 0x04: spawn level */
    s32 init_ammo;           /* 0x08: spawn ammo */
    s32 weapon;              /* 0x0c: the weapon id in the slot */
    s32 level;               /* 0x10: 0..WEAPON_LEVEL_MAX */
    s32 ammo;                /* 0x14: 0..WEAPON_AMMO_MAX */
    struct WeaponDef *enabled; /* 0x18: the slot's weapon (s15.h); NULL = no weapon in this slot */
} WeaponSlot; /* 0x1c bytes */

/* An integer counter moving towards a target: the fuel meter (MeterAnim_Start, S03; MeterAnim_Step etc., S12). */
typedef struct MeterAnim {
    s32 accum;               /* 0x00: 1/1000 units not yet taken (500 at restart) */
    u32 last_time;           /* 0x04: g_gameTime of the last step */
    s32 rate;                /* 0x08: units per 1000 ticks, signed */
    s32 value;               /* 0x0c: MeterAnim_Step returns it */
    s32 target;              /* 0x10: the step stops here */
} MeterAnim; /* 0x14 bytes */

/* The kind data (Entity.ext) of a unit: an entity of kind >= 7. Use it with ENTITY_UNIT(e). */
typedef struct UnitExt {
    u8 unknown_000[0xb8];
    struct Entity *attacker; /* 0x0b8: the source of the last explosion that hit it */
    u8 unknown_0bc[0x10];
    s32 kind6_timed;         /* 0x0cc: kind 6: > 0 = the deadline clears (UNIT_KIND6_TIMED, s04.h) */
    u32 kind6_deadline;      /* 0x0d0: kind 6: g_gameTime deadline; -1 = frozen (UNIT_KIND6_TIMER) */
    u8 unknown_0d4[0x28];
    s32 max_health;          /* 0x0fc */
    s32 health;              /* 0x100: damage is subtracted from it */
    u8 unknown_104[0x18];
    s32 hud_icon;            /* 0x11c: texture id shown in another unit's slot; <= 0 none (UNIT_HUD_ICON) */
    u32 unknown_120;
    s32 team;                /* 0x124: 0..3, index into g_teamColors (UNIT_TEAM) */
    s32 player_num;          /* 0x128: 1..12 (UNIT_PLAYER_NUM, s10.h) */
    u32 lockable;            /* 0x12c: nonzero: Viewport_FindLockTarget may pick the unit */
    u8 unknown_130[0x8];
    s32 player_index_init;  /* 0x138: spawn value of player_index */
    s32 player_index;        /* 0x13c: 0..3: g_viewports index, g_playerUnitMask bit */
    Player *player;          /* 0x140: NULL = not a player's unit (the Player is S29's Viewport) */
    s32 meter_shown;         /* 0x144: > 0: refills start the fuel meter animation; s04.h reads it as "inputs
                              * come from a controller" (UNIT_CONTROLLED), s10.h as "stops tracer impulses" */
    u32 unknown_148;
    u32 value_150_init;      /* 0x14c: spawn value of value_150 */
    u32 value_150;           /* 0x150: EntityExtB.value_150 */
    u32 no_rumble_init;      /* 0x154: spawn value of no_rumble */
    u32 no_rumble;           /* 0x158: nonzero = damage does not rumble the pad */
    f32 steer_input;         /* 0x15c: -1..1, from the stick x (UNIT_STEER_INPUT, s14.h) */
    f32 pitch_input;         /* 0x160: -1..1, from the stick y (UNIT_PITCH_INPUT) */
    f32 track_throttle_init; /* 0x164: spawn value of track_throttle */
    f32 track_throttle;      /* 0x168: set by the track op TRACK_OP_SPEED (UNIT_TRACK_THROTTLE, s25.h) */
    s32 track_ramp_ticks;    /* 0x16c: UNIT_TRACK_RAMP_TICKS */
    s32 ramp_ticks_down;     /* 0x170: ramp ticks when |throttle| grows; also the impact ramp (s04.h, s08.h) */
    RampedValue throttle;    /* 0x174: limits set to -1..1 when fuel is refilled */
    u32 bonus_start;         /* 0x190: g_gameTime when the bonus time started */
    u32 bonus_end;           /* 0x194: g_gameTime when it ends */
    Transform start_xf;      /* 0x198: body transform at spawn, then the last safe pose (UNIT_START_XF) */
    Transform start_xf_b;    /* 0x1c8: a second copy (UNIT_START_XF_B) */
    Vec3 default_accel_dir;  /* 0x1f8: spawn ZoneAccel (UNIT_DEFAULT_ACCEL, s03_spawn.h) */
    f32 default_accel_scale; /* 0x204 */
    s32 def_id;              /* 0x208: > 0: GameWorld.unit_defs index + 1 */
    struct UnitDef *def;     /* 0x20c: s15.h, NULL for some units (UNIT_DEF); EntityExtB.cam_mounts is this word */
    struct UnitSlots *slots_info; /* 0x210: s15.h (UNIT_SLOTS) */
    u32 beam_mask;           /* 0x214: kinds 10..12: wheel contacts, bit i = wheel i down (Unit_UpdateContacts;
                              * UNIT_WHEEL_DRIVE_MASK, s04.h); S10 reads it as beam bits (UNIT_BEAM_MASK) */
    u32 body_contacts;       /* 0x218: bit i: UNIT_DEF_BODY_POINTS[i] touches (UNIT_BODY_CONTACTS, s14.h) */
    u32 righting_deadline;   /* 0x21c: g_gameTime when righting may start (UNIT_RIGHTING_DEADLINE, s12.h) */
    s32 fuel_max;            /* 0x220 */
    s32 fuel;                /* 0x224 */
    MeterAnim fuel_meter;    /* 0x228 */
    s32 slot1_weapon;        /* 0x23c: > 0: slot 1's weapon with ENTITY_STATE_SLOT1_LOCKED */
    s32 weapon;              /* 0x240: selected weapon slot (UNIT_WEAPON, s15.h) */
    WeaponSlot slots[WEAPON_SLOT_COUNT]; /* 0x244 */
    s32 cam_mode;            /* 0x2b4: EntityExtB.cam_mode; > 1: Viewport.cam_tilt is reset */
    s32 cam_index;           /* 0x2b8: EntityExtB.cam_index; nonzero: a camera mount is in use */
    struct Entity *next_b;   /* 0x2bc: EntityExtB.next */
    u8 unknown_2c0[0xc];     /* 0x2c0: kinds 11, 12: an AimNode, body roll (UNIT_ROLL_NODE, s04.h) */
    f32 k10_speed_back;      /* 0x2cc: kind 10: track speed at throttle -1 (also its speed limit, s08.h) */
    f32 k10_speed_fwd;       /* 0x2d0: kind 10: at throttle 1 */
    u8 unknown_2d4[0xc];     /* 0x2d4: kind 12: an AimNode, body pitch (UNIT_TILT_NODE) */
    f32 k11_speed;           /* 0x2e0: kind 11 */
    u8 unknown_2e4[0xc];
    f32 k12_speed_back;      /* 0x2f0: kind 12 (speed 0) */
    f32 k12_speed_fwd;       /* 0x2f4: kind 12 */
} UnitExt;

/* The unit data of entity e (an Entity *, kind >= 7). */
#define ENTITY_UNIT(e) ((UnitExt *)(e)->ext.base)

/* Entity word 0x00 (Entity.hit_time): g_gameTime when the entity was last damaged. */
#define ENTITY_HIT_TIME(e) (*(u32 *)(e))

/* Entity.state_flags bits used by S06 and S28 (s29.h and s19.h define the others). */
#define ENTITY_STATE_PLAYER 0x00000001u      /* a player's unit */
#define ENTITY_STATE_BLOCKING 0x00000008u    /* Entity_SetBlocking: other bodies cannot overlap it */
#define ENTITY_STATE_DAMAGEABLE 0x00000020u  /* explosions damage it */
#define ENTITY_STATE_INVULNERABLE 0x00000200u
#define ENTITY_STATE_HIT 0x00004000u         /* set when damaged */
#define ENTITY_STATE_BONUS_TIME 0x00008000u  /* bonus time running (UnitExt.bonus_start/bonus_end) */
#define ENTITY_STATE_FUEL_EMPTY 0x00010000u  /* cleared by Unit_RefillFuel */
#define ENTITY_STATE_SLOT1_LOCKED 0x08000000u /* weapon slot 1 takes no ammo or levels */

/* ---- Pickups (Pickup_Apply) ---- */

#define PICKUP_MAIN_LEVEL 1  /* Unit_RaiseMainWeaponLevel */
#define PICKUP_LEVELS 2      /* Unit_RaiseWeaponLevels */
#define PICKUP_AMMO1 3       /* Unit_AddAmmo1 (amount) */
#define PICKUP_AMMO2 4       /* Unit_AddAmmo2 (amount) */
#define PICKUP_AMMO3 5       /* Unit_AddAmmo3 (amount) */
#define PICKUP_BONUS_TIME 6  /* Unit_AddBonusTime (amount = ticks) */
#define PICKUP_FUEL 7        /* Unit_RefillFuel */
#define PICKUP_HEALTH 8      /* Unit_RefillHealth */

/* Sound ids played by Pickup_Apply and Cheat_Update. Play a sound at a position with S10's
 * fn_8c041cfe(entity, sound, pos): pass the arguments in that C order (they land in r4, r5, r6). */
#define SOUND_PICKUP_MAIN_LEVEL 0x4000000au
#define SOUND_PICKUP_LEVELS 0x4000000bu
#define SOUND_PICKUP_AMMO 0x4000000du
#define SOUND_PICKUP_BONUS_TIME 0x4000000cu
#define SOUND_PICKUP_REFILL 0x40000009u      /* fuel and health */
#define SOUND_CHEAT 0x40000004u

/* ---- Cheat codes ----
 * Each frame the trigger is held, a nonzero PadState.pressed is appended to g_cheatInput (the last
 * CHEAT_CODE_LENGTH presses, newest last; g_cheatInputCount of them are valid) and compared with each
 * g_cheatCodes entry. A partial match keeps the input alive until g_cheatDeadline (now + CHEAT_TIMEOUT).
 * Cheat_Update's sound call: fn_8c04ba3a(fn_8c040ff2(SOUND_CHEAT), 0, 0, 0, 1, 0). The raw prototype of
 * fn_8c04ba3a lists r4..r7 then two stack arguments; the original passes 1 as the first stack argument
 * (and fr4 = 0.0, which the raw prototype cannot express: see the request file). */
#define CHEAT_CODE_LENGTH 6
#define CHEAT_CODE_COUNT 17
#define CHEAT_TIMEOUT 1500
#define CHEAT_TRIGGER_MIN 0.199999988f  /* exactly this float, not 0.2f */

/* g_gameFlags bits (S24's g_gameFlags) that cheat 0 (refill ammo) tests. */
#define GAME_FLAG_SCENE_RUNNING 0x08u /* set when a chosen scene starts; Scene_Finish clears it */
#define GAME_FLAG_PAUSED 0x10u        /* the pause snapshot, default fog and pause callbacks */
#define GAME_FLAG_CHEAT_08 GAME_FLAG_SCENE_RUNNING /* old names */
#define GAME_FLAG_CHEAT_10 GAME_FLAG_PAUSED

#endif
