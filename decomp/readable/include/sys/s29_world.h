/* S29: the game world and the viewports (included by s29.h; see there for which types may be used by value).
 * Several systems describe the same words through macros in their own headers; the comments name them. */
#ifndef S29_WORLD_H
#define S29_WORLD_H

struct WeaponDef;
struct EffectDef;
struct SoundDef;
struct Zone;
struct EntityLayerDef;
struct ScriptBlob;
struct UnitDef;
struct InputMap;

/* A world entity list: {head, tail, count}. tail points at the link word to fill next (the head itself while
 * empty). A list is linked through a word of each entity's kind data (World_ResetEntityLists, EntityList_Append). */
typedef struct EntityList {
    Entity *head;            /* 0x00 */
    Entity **tail;           /* 0x04: where EntityList_Append stores the next entity */
    s32 count;               /* 0x08 */
} EntityList;

/* A world (GameWorld g_levelWorld and g_sharedWorld, names/S01.json; WORLD_SIZE bytes). Ids with RES_SHARED_ID
 * resolve in g_sharedWorld. The entity lists are {head, tail, count or on-flag} (EntityList; s03.h's
 * WORLD_LIST_* view them as one). Scene_ApplyHeader (S02) fills the counts and tables from the SceneHeader. */
typedef struct GameWorld {
    u32 header_words[3];     /* 0x000: copied from the scene header */
    u32 unknown_00c;
    u32 word_10;             /* 0x010 */
    Projection proj;         /* 0x014: World_SetupDefaultProjection */
    u8 unknown_040[0x2c];
    f32 far_z;               /* 0x06c */
    f32 near_z;              /* 0x070 */
    u32 target;              /* 0x074: set by World_SetTarget */
    u32 arrow_rot_valid;     /* 0x078: nonzero: arrow_rot is set */
    const Vec3 *target_pos;  /* 0x07c: cleared by World_SetTarget */
    Mat3 arrow_rot;          /* 0x080: the direction arrow's rotation */
    s32 entity_count;        /* 0x0a4: WORLD_ENTITY_COUNT (s03.h) */
    const EntityDesc **entity_descs; /* 0x0a8: [id - 1] (WORLD_ENTITY_DESCS) */
    WorldMemory mem;         /* 0x0ac: heap, buffers, object pools, spatial grid (WORLD_MEMORY, s01.h) */
    s32 locator_count;       /* 0x144 */
    Transform *locators;     /* 0x148: locators[id - 1] */
    s32 script_count;        /* 0x14c */
    const u16 **scripts;     /* 0x150: per-id script bytecode (16-bit opcodes) */
    s32 grid_object_count;   /* 0x154: the scene's zone count (SceneHeader.zone_count) */
    GridObject *grid_objects; /* 0x158 */
    struct Zone *zones;      /* 0x15c: the scene's zone table (WORLD_ZONES, s09_world.h) */
    s32 var_count;           /* 0x160 */
    u32 vars_size;           /* 0x164 */
    u32 *var_offsets;        /* 0x168 */
    u8 *global_vars;         /* 0x16c: script global variables (byte offsets) */
    s32 layer_def_count;     /* 0x170 */
    const struct EntityLayerDef **layer_defs; /* 0x174: [layer id - 1] (WORLD_LAYER_DEFS) */
    u32 script_blob_count;   /* 0x178: read and ignored by Script_StartThread */
    struct ScriptBlob **script_blobs; /* 0x17c: [script id - 1] (WORLD_SCRIPT_BLOBS) */
    s32 unit_def_count;      /* 0x180 */
    struct UnitDef **unit_defs; /* 0x184: [unit def id - 1] (WORLD_UNIT_DEFS) */
    s32 weapon_def_count;    /* 0x188 */
    struct WeaponDef **weapon_defs; /* 0x18c: by id - 1 (WORLD_WEAPON_DEFS, s10.h) */
    u32 value_190;           /* 0x190 */
    u32 value_194;           /* 0x194 */
    u32 value_198;           /* 0x198 */
    s32 texture_count;       /* 0x19c */
    s32 sys_texture_count;   /* 0x1a0 */
    u32 value_1a4;           /* 0x1a4 */
    s32 sound_count;         /* 0x1a8 */
    u32 value_1ac;           /* 0x1ac */
    SlotPool slot_pool;      /* 0x1b0: g_slotPool points at the current world's */
    Entity **entities;       /* 0x1c8: entities[id - 1] */
    SpriteTexture *textures; /* 0x1cc: the world's texture table (WORLD_TEXTURES, s15.h) */
    LibSoundSample *sound_samples; /* 0x1d0: 0x18-byte records (WORLD_SOUND_SAMPLES, s23.h) */
    void *table_1d4;         /* 0x1d4: GHQ entry 3, not relocated */
    Mesh **meshes;           /* 0x1d8: World_GetMesh, ids are 1-based */
    void **anims;            /* 0x1dc: World_GetAnim (WORLD_ANIMS) */
    const struct EffectDef **effect_defs; /* 0x1e0: WORLD_EFFECT_DEFS (s10.h) */
    const struct SoundDef **sound_defs;   /* 0x1e4: WORLD_SOUND_DEFS (s10.h) */
    TextFont **fonts;        /* 0x1e8: fonts[id - 1] (World_GetFont) */
    Entity *grid_list;       /* 0x1ec: kind 3, grid node updated each frame, linked by ext word 0x78 */
    Entity **grid_list_tail; /* 0x1f0 */
    u32 grid_list_on;        /* 0x1f4 */
    Entity *hook_list;       /* 0x1f8: kind 1, World_RunEntityHooks, linked by ext.base->hook_next */
    Entity **hook_tail;      /* 0x1fc */
    s32 hook_count;          /* 0x200 */
    Entity *mesh_list;       /* 0x204: kind 5, linked by ext.mesh->next */
    Entity **mesh_tail;      /* 0x208 */
    u32 mesh_list_on;        /* 0x20c */
    Entity *pickups;         /* 0x210: kind 6, WORLD_PICKUPS (s08.h) */
    Entity **pickup_tail;    /* 0x214 */
    s32 pickup_count;        /* 0x218 */
    Entity *list_a;          /* 0x21c: kind 7, linked by ext.a->next */
    Entity **list_a_tail;    /* 0x220 */
    s32 list_a_count;        /* 0x224: 0 = list A not updated */
    EntityList shadow_list;  /* 0x228: kind 8, linked by ext word 0x134 (WORLD_SHADOW_LIST, s27.h);
                              * count 0 = not drawn */
    Entity *list_b;          /* 0x234: kind 9 (every unit), linked by ext.b->next */
    Entity **list_b_tail;    /* 0x238 */
    s32 list_b_count;        /* 0x23c: 0 = list B not updated */
    EntityList list_k10;     /* 0x240: kind 10, ext word 0x2e0 (ENTITY_EXT_NEXT_K10) */
    EntityList list_k11;     /* 0x24c: kind 11, ext word 0x2f0 */
    EntityList list_k12;     /* 0x258: kind 12, ext word 0x2fc */
} GameWorld; /* 0x264 bytes (WORLD_SIZE) */

/* ---- Viewports ---- */

/* The camera of a viewport (Viewport.camera); S09's fn_8c05ff8c finishes it. Viewport + 0x1c0 (cam_state_a,
 * cam_state_b, cam_state_c, then this) is passed to Grid_ShapeHitsBlocker as a BodyShape: eye_copy is its
 * center and extent_len its radius. */
typedef struct ViewCamera {
    Vec3 eye_copy;           /* 0x00: copy of eye, made by fn_8c05ff8c */
    f32 extent_len;          /* 0x0c: length of extent, set by fn_8c05ff8c */
    Vec3 eye;                /* 0x10 */
    Mat3 rot;                /* 0x1c: the inverse of the attached transform */
    Vec3 extent;             /* 0x40: (x, y, 1) */
} ViewCamera;

/* Unit stats kept between the scenes of a group-9 level (Unit_SaveStats, Unit_RestoreStats). */
typedef struct SavedUnitStats {
    f32 health;              /* 0x00: health / max_health */
    f32 fuel;                /* 0x04: fuel / fuel_max */
    s32 ammo[3];             /* 0x08: slots[1..3].ammo */
} SavedUnitStats; /* 0x14 bytes */

/* A player's view (g_viewports, VIEWPORT_COUNT of them). s06.h's Player is a typedef of it. */
typedef struct Viewport {
    u32 flags;               /* 0x00: VIEWPORT_* (s21.h) */
    u32 unknown_04;
    u32 value_08;            /* 0x08: the unit may be switched (halted, or parked) (Entity_GetViewField8);
                              * cleared by Viewport_ResetCamera */
    u8 unknown_0c[0x1c];     /* 0x0c..0x37 is a Projection (VIEWPORT_PROJ): size, rectangle, offsets */
    f32 aspect_x;            /* 0x28: proj.scale_x; extent.x = aspect_x * cam_distance * 0.55 */
    f32 aspect_y;            /* 0x2c: proj.scale_y */
    f32 cam_distance;        /* 0x30: proj.near_z; eye distance along the transform's third row */
    f32 far_z;               /* 0x34: proj.far_z */
    Projection inset;        /* 0x38: a 128 x 128 view */
    s32 screen_x;            /* 0x64: screen rectangle, pixels (VIEWPORT_SCREEN_*, s15.h) */
    s32 screen_y;            /* 0x68 */
    s32 screen_w;            /* 0x6c */
    s32 screen_h;            /* 0x70 */
    f32 hud_rect[4];         /* 0x74: s15.h's HudRect (VIEWPORT_HUD); S21 reads [1] as the inset's y */
    struct Entity *followed; /* 0x84: the unit seen (VIEWPORT_ENTITY, Player.entity) */
    s32 follow_mode;         /* 0x88: VIEW_FOLLOW_* */
    struct Entity *watched;  /* 0x8c: Viewport_IsWatching */
    struct Entity *attacker; /* 0x90: Player.attacker */
    u32 hud_off;             /* 0x94: nonzero: no targeting display (VIEWPORT_HUD_OFF); 0: the unit's sounds play
                              * unplaced (S10) */
    u32 unknown_98;
    s32 unit_count;          /* 0x9c: > 0: units is valid */
    struct Entity *units[30]; /* 0xa0: the player's units (Hud_DrawUnitIcons) */
    u32 time_118;            /* 0x118: g_gameTime stamps (Viewport_StampTime118 / 11C) */
    u32 time_11c;            /* 0x11c */
    Vec3 main_aim_point;     /* 0x120: where the main weapon's aim ray ends (Viewport_UpdateLockOn) */
    u32 main_aim_color;      /* 0x12c: ARGB of the main weapon's aim icon: 0xff00ff00 = the ray hits */
    Vec3 eye;               /* 0x130: line-of-sight rays start here (VIEWPORT_EYE) */
    Vec3 aim_point;          /* 0x13c: the point the unit's weapon aims at (Camera_UpdateKind10) */
    u32 unknown_148;
    u32 lock;                /* 0x14c: the locked entity (VIEWPORT_LOCK) */
    u32 lock_time;           /* 0x150: g_gameTime when the lock started */
    Transform prev_cam_xf;   /* 0x154 */
    Transform cam_xf;        /* 0x184: its pos (0x1a8) is VIEWPORT_FOG_POS */
    s32 cam_tilt;            /* 0x1b4: camera tilt offset, angle units (kind 10: pitch, kind 11: roll);
                              * CAM_LAG_RESET restarts it */
    s32 cam_pitch_lag;       /* 0x1b8: smoothed pitch lean, angle units (Camera_UpdateKind11) */
    s32 cam_yaw_lag;         /* 0x1bc: smoothed yaw lean (turn steps), angle units */
    u8 cam_state_a;          /* 0x1c0: cleared when a camera is attached */
    u8 cam_state_b;          /* 0x1c1: cleared when a camera is attached */
    u16 cam_state_c;         /* 0x1c2: cleared when a camera is attached */
    ViewCamera camera;       /* 0x1c4 */
    PadState *pad;           /* 0x210: Player.pad */
    s32 port;                /* 0x214: controller port */
    s32 pad_status;          /* 0x218: PAD_STATUS_* (VIEWPORT_PAD_STATUS, s09.h) */
    u32 trigger_latch;       /* 0x21c: TRIGGER_LATCH_* (VIEWPORT_TRIGGER_LATCH, s14.h) */
    struct InputMap *input_map; /* 0x220: VIEWPORT_INPUT_MAP (s09.h) */
    u32 halt_time;           /* 0x224: g_gameTime the unit was seen halted; 0 = not */
    u32 low_fuel_start;      /* 0x228: g_gameTime the low-fuel warning began; 0 = off (s12.h) */
    s32 low_fuel_beeps;      /* 0x22c: PLAYER_BEEP_COUNT (s12.h) */
    u32 fire_start;          /* 0x230: g_gameTime main fire was pressed; 0 = up */
    u32 last_shot;           /* 0x234: g_gameTime of the last main shot */
    u32 last_launch;         /* 0x238: g_gameTime of the last secondary fire */
    s32 mount_override;      /* 0x23c */
    s32 value_240;           /* 0x240: -1 after Viewport_ResetCamera */
    u8 unknown_244[0x8];
    f32 follow_dist;         /* 0x24c: smoothed anchor distance (Camera_SmoothFollow; 8192 after reset) */
    u32 bump_on;             /* 0x250: Camera_SmoothFollow: the distance is pushed in */
    f32 bump_dist;           /* 0x254 */
    SavedUnitStats saved_stats; /* 0x258: group-9 levels (VIEWPORT_SAVED_STATS, s03.h) */
} Viewport; /* 0x26c bytes */

#define VIEWPORT_COUNT 4
#define CAM_LAG_RESET 0xa0000 /* Viewport.cam_tilt: no previous value; the next one is taken as is */
#define VIEWPORT_PROJ(vp) ((Projection *)((u8 *)(vp) + 0x0c))

#endif
