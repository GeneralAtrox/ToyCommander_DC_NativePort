/* S15: HUD drawing (textured sprites at a depth layer, unit meters, weapon icons, dial needles), 2D/3D line
 * drawing and point projection, Vec2 helpers, texture lookup by id, the TV screen margins, and a randomized
 * emitter. Entity, Viewport (S29), UnitExt, WeaponSlot (S06), SpriteTexture, PvrPolyHeader (S18) are other
 * systems' types: s18_sprite.h and s29.h are included here (both only depend on earlier headers); the macros
 * below read fields those systems have not declared yet (see requests/S15.md). */
#ifndef S15_H
#define S15_H

#include "s18_sprite.h"
#include "s29.h"

/* ---- Textures (S18's SpriteTexture, 0x3c bytes each) ---- */

/* Texture ids for Texture_Get. Ids count from 1; bit 30 or bit 29 selects another table. */
#define TEXTURE_ID_NONE 0xffffffffu      /* Texture_Get returns NULL */
#define TEXTURE_ID_CURRENT 0xfffffffeu   /* Texture_Get returns g_currentTexture */
#define TEXTURE_ID_TABLE_B 0x40000000u  /* look up in g_sharedWorld (else g_levelWorld) */
#define TEXTURE_ID_TABLE_C 0x20000000u  /* look up in g_sysTextures (no error when missing) */

/* The texture table of a world (GameWorld + 0x1cc; S29 has not declared it): textures[id - 1]. A texture
 * whose width is 0.0f is missing (Texture_Get then prints g_strNullTexture to g_errorStream, except for
 * TEXTURE_ID_TABLE_C ids). */
#define WORLD_TEXTURES(w) (*(SpriteTexture **)((u8 *)(w) + 0x1cc))
#define TEXTURE_ID_TEAM_ICON 0x40000005u /* + team (0..3) */
#define TEXTURE_ID_HUD_ANIM 0x40000011u  /* frame 0 of the animated HUD texture; + frame for frames 1..15 */
#define TEXTURE_ID_SPARE_VIEW 0x4000000au /* drawn in the unused quarter when three viewports are in use */

/* SpriteTexture words S18 has not declared, copied between textures to animate one: the texture control word
 * (TCW) and, at 0x24, the texture memory address (S05's reading). */
#define TEXTURE_IMAGE(t) (*(u32 *)((u8 *)(t) + 0x04))     /* the TCW */
#define TEXTURE_IMAGE_24(t) (*(u32 *)((u8 *)(t) + 0x24))  /* texture memory address */

/* The image words of a texture (TEXTURE_IMAGE, TEXTURE_IMAGE_24). */
typedef struct TextureImage {
    u32 image;               /* TEXTURE_IMAGE */
    u32 image_24;            /* TEXTURE_IMAGE_24 */
} TextureImage;

#define HUD_ANIM_FRAME_COUNT 16  /* frame = (s32)(g_gameTime * (1 / 83.0)) & 15 */

/* ---- Polygon headers ---- */

/* Index bits of S18's g_pvrHeaders[16] (as PvrHeaders_InitAll builds them). */
#define PVR_HEADER_GOURAUD 1
#define PVR_HEADER_TEXTURED 2
#define PVR_HEADER_NO_DEPTH 4
#define PVR_HEADER_ALPHA 8

/* ---- Sprites at a depth layer ----
 * The depth of a HUD sprite is the base depth (S18's g_spriteDepthAlpha when Texture_HasAlpha, else
 * g_spriteDepthNoAlpha) minus a small layer offset (literals such as 0.1002f), so later layers draw on top. */

/* ---- Lines and projection ---- */

/* A point projected to the screen by Camera_ProjectPoint. */
typedef struct ScreenPoint {
    f32 depth;               /* 0x00: camera-space z */
    f32 x;                   /* 0x04: screen x */
    f32 y;                   /* 0x08: screen y */
    union {
        f32 inv_depth;       /* 1 / depth when the point is in front of the near plane */
        u32 bits;            /* SCREEN_POINT_BEHIND / SCREEN_POINT_UNSET otherwise */
    } w;                     /* 0x0c */
} ScreenPoint; /* 0x10 bytes */

#define SCREEN_POINT_BEHIND 0xffffffffu  /* written by Camera_ProjectPoint */
#define SCREEN_POINT_UNSET 0xfffffffeu

#define COLOR_WHITE 0xffffffffu        /* ARGB */
#define COLOR_RGB_MASK 0x00ffffffu
#define COLOR_ALPHA_SHIFT 24
#define COLOR_METER_FILL 0xb000ff00u   /* Hud_DrawMeterBar: the filled part (green) */
#define COLOR_METER_EMPTY 0x90ff0000u  /* Hud_DrawMeterBar: the rest (red) */

#define BOX_CORNER_COUNT 8     /* Draw_Box3D: corners 0..3 one face, 4..7 the opposite face */
#define RING_POINT_COUNT 16    /* Draw_Ring16, Draw_Spokes16 */

/* ---- Viewport fields S29 has not declared (Viewport, 0x26c bytes; see requests/S15.md) ---- */

#define VIEWPORT_ACTIVE_MASK 0xbu  /* Viewport.flags: the viewport is in use when any of these is set */

#define VIEWPORT_SCREEN_X(vp) (*(s32 *)((u8 *)(vp) + 0x64))   /* screen rectangle, pixels */
#define VIEWPORT_SCREEN_Y(vp) (*(s32 *)((u8 *)(vp) + 0x68))
#define VIEWPORT_SCREEN_W(vp) (*(s32 *)((u8 *)(vp) + 0x6c))
#define VIEWPORT_SCREEN_H(vp) (*(s32 *)((u8 *)(vp) + 0x70))
#define VIEWPORT_HUD(vp) ((HudRect *)((u8 *)(vp) + 0x74))     /* where the HUD is drawn */
#define VIEWPORT_ENTITY(vp) (*(Entity **)((u8 *)(vp) + 0x84)) /* the unit seen (Player.entity in s06.h) */
#define VIEWPORT_HUD_OFF(vp) (*(u32 *)((u8 *)(vp) + 0x94))    /* nonzero: no targeting display */
#define VIEWPORT_EYE(vp) ((Vec3 *)((u8 *)(vp) + 0x130))       /* camera position (line-of-sight rays) */
#define VIEWPORT_LOCK(vp) (*(u32 *)((u8 *)(vp) + 0x14c))      /* cleared when the unit is halted */
#define VIEWPORT_LOCK_TIME(vp) (*(u32 *)((u8 *)(vp) + 0x150)) /* g_gameTime when the lock started */

/* The HUD area of a viewport, screen coordinates. */
typedef struct HudRect {
    f32 left;                /* 0x00 */
    f32 top;                 /* 0x04 */
    f32 right;               /* 0x08 */
    f32 bottom;              /* 0x0c */
} HudRect;

/* ---- Units: fields S06's UnitExt has not declared (ENTITY_UNIT(e) gives the UnitExt) ---- */

struct UnitDef;
struct UnitSlots;

#define UNIT_HUD_ICON(u) (*(s32 *)((u8 *)(u) + 0x11c))   /* texture id shown in another unit's slot; <= 0 none */
#define UNIT_TEAM(u) (*(s32 *)((u8 *)(u) + 0x124))       /* 0..3: index into g_teamColors */
#define UNIT_DEF(u) (*(struct UnitDef **)((u8 *)(u) + 0x20c))     /* NULL for some units */
#define UNIT_SLOTS(u) (*(struct UnitSlots **)((u8 *)(u) + 0x210))
#define UNIT_WEAPON(u) (*(s32 *)((u8 *)(u) + 0x240))     /* selected weapon slot (index into slots[]) */

#define TEAM_COUNT 4

/* Slot frame icons of a unit's HUD (UnitDef.slot_icons). */
typedef struct HudSlotIcons {
    s32 count;               /* 0x00: slots drawn */
    u32 unknown_04;
    u32 frame_tex;           /* 0x08: texture id of a slot frame */
    u32 frame_selected_tex;  /* 0x0c: texture id of the selected slot's frame */
    s32 load_sound;          /* 0x10: sound ids (HUD_SLOT_*_SOUND, s14.h); > 0 = play */
    s32 unload_sound;        /* 0x14 */
    s32 fail_sound;          /* 0x18: slots full, or the unload failed */
} HudSlotIcons;

/* Texture ids of a unit's meters (UnitDef.meters, UnitDef.meters_alt); <= 0 = not drawn. An icon blinks
 * (drawn only while g_gameTime & 0x200) when its value is below 20%. */
typedef struct HudMeterIcons {
    s32 frame_tex;           /* 0x00 */
    s32 tex_04;              /* 0x04 */
    s32 fuel_tex;            /* 0x08: fuel icon; its gauge shows UnitExt fuel / fuel_max */
    s32 health_tex;          /* 0x0c: health icon; its gauge shows UnitExt health / max_health */
    s32 tex_10;              /* 0x10 */
} HudMeterIcons;

/* UnitDef.flags */
#define UNIT_DEF_UNARMED 0x0001u     /* no weapons: no weapon pickups, no targeting display; gives HUD item slots */
#define UNIT_DEF_TARGETING 0x0040u   /* has a targeting display */
#define UNIT_DEF_METERS 0x2000u      /* draw meters (normal scenes) */
#define UNIT_DEF_METERS_ALT 0x4000u  /* draw meters_alt (when g_sceneIsGroup9) */

/* The static description of a unit kind. S10 (guns, launchers, beams, engine; UNIT_FX_DEF, s10.h) and S04
 * (wheels, spin joints, gun pitch, treads; UNIT_RIG_DEF, s04.h) read the same object. The element types are
 * theirs (s04.h, s10.h come later): struct tags here. Counts give the length of the list after them. */
typedef struct UnitDef {
    s32 steer_count;         /* 0x00 */
    const struct UnitSteerJoint *steer; /* 0x04: steered wheels (s04.h) */
    s32 wheel_count;         /* 0x08: at most 32 (UNIT_WHEEL_DRIVE_MASK bits) */
    const struct UnitWheelDef *wheels; /* 0x0c: rolling wheels (s04.h) */
    s32 spin_x_count;        /* 0x10: joints spun about x (rot_x) */
    const s32 *spin_x;       /* 0x14 */
    s32 spin_y_count;        /* 0x18 */
    const s32 *spin_y;       /* 0x1c */
    s32 spin_z_count;        /* 0x20 */
    const s32 *spin_z;       /* 0x24 */
    s32 gun_count;           /* 0x28 */
    const struct UnitGun *guns; /* 0x2c: tracers (Unit_FireGuns, s10.h) */
    s32 launcher_count;      /* 0x30 */
    const struct UnitGun *launchers; /* 0x34: projectiles (Unit_FireLaunchers) */
    s32 gun_pitch_count;     /* 0x38 */
    const struct UnitGunPitchDef *gun_pitch; /* 0x3c: gun pitch joints (s04.h) */
    s32 beam_count;          /* 0x40 */
    const struct UnitBeam *beams; /* 0x44: s10.h */
    u32 flags;               /* 0x48: UNIT_DEF_* (here, s04.h and s10.h) */
    HudSlotIcons *slot_icons; /* 0x4c */
    const s32 *static_pose;  /* 0x50: the pose anim id is its first word (UNIT_DEF_STATIC_POSE) */
    const s32 *motor_sound;  /* 0x54: -> sound id (UNIT_DEF_SLOT_2C) */
    const s32 *action_sound; /* 0x58: -> sound id, take-off/landing (UNIT_DEF_HAS_ACTION_SOUND, s14.h) */
    const s32 *turn_sound;   /* 0x5c: -> sound id (UNIT_DEF_SLOT_30) */
    const s32 *body_points;  /* 0x60: UNIT_BODY_POINT_COUNT body point indexes (UNIT_DEF_HAS_BODY_POINTS) */
    void *value_64;          /* 0x64 */
    u32 unknown_68;
    const void *ptr_6c;      /* 0x6c..0x7c: offsets that Scene_RelocUnitDefs turns into pointers */
    const void *ptr_70;      /* 0x70 */
    const void *ptr_74;      /* 0x74 */
    const void *ptr_78;      /* 0x78 */
    const void *ptr_7c;      /* 0x7c */
    HudMeterIcons *meters;   /* 0x80 */
    HudMeterIcons *meters_alt; /* 0x84 */
    u32 unknown_88;          /* 0x88: const UnitLaunchPoints * (UNIT_DEF_HAS_LAUNCH_POINTS, s14.h) */
    const struct UnitEngineFx *engine; /* 0x8c: engine sound and effect (UNIT_DEF_ENGINE_FX, s10.h) */
    u32 unknown_90;          /* 0x90: const s32 *pose_90 (UNIT_DEF_POSE_90, s03.h) */
    const f32 *tread_rates;  /* 0x94: [0] left, [1] right tread texture scroll per unit of speed (UNIT_DEF_TREADS) */
} UnitDef; /* at least 0x98 bytes */

/* A unit's runtime state (UNIT_SLOTS): the units held in its HUD slots, and the nodes and effects that go
 * with its UnitDef lists (S10's UNIT_FX and S04's UNIT_RIG read it too). */
typedef struct UnitSlots {
    struct AimNode *steer;   /* 0x00: one per UnitDef.steer (s11.h) */
    struct WheelSpin *wheels; /* 0x04: one per UnitDef.wheels (s04.h) */
    struct AimNode *spin_x;  /* 0x08: one per UnitDef.spin_x */
    struct AimNode *spin_y;  /* 0x0c */
    struct AimNode *spin_z;  /* 0x10 */
    struct FxEmitter **beams; /* 0x14: one per UnitDef.beams; NULL = not running (s10_fx.h) */
    f32 *tread_uv;           /* 0x18: [0] left, [1] right tread texture offset, kept in [-1, 1] */
    u32 unknown_1c;          /* 0x1c: the item count */
    s32 selected;            /* 0x20: slot index */
    Entity **items;          /* 0x24: one per slot; NULL = empty */
    struct UnitEngineState *engine; /* 0x28: s10.h */
    s32 *motor_sound;        /* 0x2c: -> sound handle, 0 = not playing (UnitDef flag UNIT_DEF_SLOT_2C) */
    s32 *turn_sound;         /* 0x30: (UNIT_DEF_SLOT_30) */
    struct AimNode *gun_pitch; /* 0x34: one per UnitDef.gun_pitch */
    s32 gun_calls;           /* 0x38: Unit_FireGuns calls */
    s32 launcher_calls;      /* 0x3c: Unit_FireLaunchers calls */
} UnitSlots; /* at least 0x40 bytes */

/* ---- Weapons (S06's WeaponSlot) ---- */

/* WeaponSlot.enabled is the slot's WeaponDef (NULL = no weapon). */
#define WEAPON_SLOT_DEF(s) ((WeaponDef *)(uintptr_t)(s)->enabled)

/* WeaponDef.flags */
#define WEAPON_DEF_ICONS 0x00004000u       /* icons is set */
#define WEAPON_DEF_ICONS_ALT 0x00008000u   /* icons_alt is set */
#define WEAPON_DEF_AIM_ICONS 0x00020000u   /* aim_icons is set */

#define WEAPON_LEVEL_MIN 1   /* icon tables have one texture id per level 1..WEAPON_LEVEL_MAX (s06.h) */

/* A weapon description. Every table is indexed by level - 1 (except kind) and is valid only when its flags
 * bit is set (WEAPON_DEF_* here and in s10.h). The element types are S10's (s10.h comes later). */
typedef struct WeaponDef {
    u32 flags;               /* 0x00: WEAPON_DEF_* */
    const s32 *kind;         /* 0x04: one WEAPON_KIND_* (not per level) */
    const s32 *mesh;         /* 0x08: mesh id */
    const s32 *launch_fx;    /* 0x0c: effect id */
    const struct WeaponTrail *trail; /* 0x10 */
    const s32 *impact_fx;    /* 0x14: effect id */
    const s32 *expire_fx;    /* 0x18: effect id */
    const struct WeaponDamage *damage; /* 0x1c */
    const s32 *lifetime;     /* 0x20: ticks */
    const s32 *launch_sound; /* 0x24: sound id */
    const s32 *loop_sound;   /* 0x28 */
    const s32 *impact_sound; /* 0x2c */
    const s32 *hit_sound;    /* 0x30: played when an entity is hit */
    const s32 *expire_sound; /* 0x34 */
    const struct WeaponFireRate *fire_rate[3]; /* 0x38: levels 1..3, flags 0x400/0x800/0x1000 (s14.h) */
    const f32 *range;        /* 0x44: tracer reach */
    const u32 *icons;        /* 0x48: [level - 1], normal scenes */
    const u32 *icons_alt;    /* 0x4c: [level - 1], when g_sceneIsGroup9 */
    const struct WeaponLaunch *launch; /* 0x50 */
    const u32 *aim_icons;    /* 0x54: [level - 1], targeting display */
    const struct WeaponBeam *beam; /* 0x58 */
    s32 zone_fx_count;       /* 0x5c */
    const struct WeaponZoneFx *zone_fx; /* 0x60 */
} WeaponDef; /* 0x64 bytes */

/* ---- Screen margins (TV safe area) ---- */

#define SCREEN_MARGIN_COUNT 4
#define SCREEN_MARGIN_VGA 4        /* all four margins on a VGA cable */
#define SCREEN_MARGIN_TV_EVEN 0x12 /* margins 0 and 2 on a TV */
#define SCREEN_MARGIN_TV_ODD 0x22  /* margins 1 and 3 on a TV */

/* ---- Input bindings (Input_FormatBinding) ---- */

#define INPUT_DEVICE_MOUSE 2     /* InputBinding.device: buttons are g_mouseButtonNames bits 0..2 */
#define INPUT_DEVICE_JOYPAD 3    /* buttons name g_joyButtonNames entries, then " (Joy " joy ")" */

/* A control binding as Input_FormatBinding describes it: "A / B (Joy 1)" into g_inputBindingText. */
typedef struct InputBinding {
    u32 unknown_00;
    s32 device;              /* 0x04: INPUT_DEVICE_* (other values: empty text) */
    u32 buttons;             /* 0x08: button bits */
    s32 joy;                 /* 0x0c: joypad number (INPUT_DEVICE_JOYPAD), printed as a number */
} InputBinding;

/* ---- Randomized emitter ---- */

/* A value picked around base: value = base + random * jitter (value = base when jitter is 0). */
typedef struct JitterInt {
    s32 base;
    s32 value;
    f32 jitter;
} JitterInt; /* 0xc bytes */

typedef struct JitterVec3 {
    Vec3 base;
    Vec3 value;
    f32 jitter;
} JitterVec3; /* 0x1c bytes */

/* Emitter.flags */
#define EMITTER_ACTIVE 0x1u
#define EMITTER_MODE_2 0x2u   /* the three modes exclude each other (Emitter_SetMode) */
#define EMITTER_MODE_4 0x4u
#define EMITTER_MODE_8 0x8u

#define EMITTER_FOREVER (-1)  /* duration 0 is stored as this */

/* A light with an animation (S25's Lights_UpdateAnimations walks g_lightList as Emitters). */
typedef struct Emitter {
    Light light;             /* 0x00: S19's Light (s19.h) */
    u32 flags;               /* 0x74: EMITTER_* */
    s32 duration;            /* 0x78 */
    JitterVec3 pos;          /* 0x7c */
    JitterVec3 dir;          /* 0x98 */
    JitterInt a;             /* 0xb4 */
    JitterInt b;             /* 0xc0 */
    JitterInt c;             /* 0xcc */
    JitterInt d;             /* 0xd8 */
    s32 value_e4;            /* 0xe4 */
    f32 value_e8;            /* 0xe8 */
    u32 start_time;          /* 0xec: g_gameTime when started */
    s32 time_left;           /* 0xf0: starts at duration */
    Vec3 start_pos;          /* 0xf4: pos.base when started */
} Emitter;

#endif
