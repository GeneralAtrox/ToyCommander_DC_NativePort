/* S29: entities and their kind data (included by s29.h; see there for which types may be used by value).
 * Several systems describe the same words through macros in their own headers; the comments name them. */
#ifndef S29_ENTITY_H
#define S29_ENTITY_H

struct Entity;
struct Projectile;
struct AimJoint;
struct CamMountSet;

#define ENTITY_KIND_FIRST_BODY 7  /* kinds from here on have a RigidBody */

/* An entity's description (GameWorld.entity_descs). */
typedef struct EntityDesc {
    s32 kind;                /* >= 7: the entity has a RigidBody; 7, 8: list A; 10, 11, 12: list B */
    u32 ext_size;            /* 0x04: kind data bytes; vars follow (ENTITY_DESC_EXT_SIZE, s03.h) */
    u32 unknown_08;
    s32 layer_count;         /* 0x0c: ENTITY_DESC_LAYER_COUNT */
    u32 script_offset;       /* 0x10: the entity's start script */
    s32 script_var;          /* 0x14: byte offset of the script id; < 0 none (ENTITY_DESC_SCRIPT_VAR, s09_world.h) */
    u32 script_source;       /* 0x18: SCRIPT_SOURCE_* */
    s32 layer_ids[1];        /* 0x1c: layer_count 1-based GameWorld layer def ids */
} EntityDesc; /* variable size */

/* Kind data (Entity.ext): the fields every kind shares; each is valid from a minimum kind (ENTITY_KIND_MIN_*
 * in s19.h). EntityExtA and EntityExtB repeat them at the same offsets. Words described elsewhere:
 * 0x78 (ENTITY_EXT_GRID_NEXT in s01.h for grid-list entities, ENTITY_EXT_ANIM_* in s04.h for animated ones),
 * 0x90 a ZoneFlow and 0xec a ZoneAccel (s10_fx.h, ENTITY_EXT_* in s10.h; they come later in types.h). */
typedef struct EntityExtBase {
    u32 unknown_00;
    struct Entity *hook_next; /* 0x04: next entity on GameWorld.hook_list */
    u8 unknown_08[0x44];
    u32 attach_mode;         /* 0x4c: kind >= 2 */
    s32 attach_id;           /* 0x50: kind >= 2 */
    s32 grid_on;             /* 0x54: > 0: the grid node is updated (GameWorld.grid_list) */
    u8 unknown_58[0x18];
    s32 anim_result;         /* 0x70: ENTITY_EXT_ANIM_* (s04.h) */
    s32 anim_current;        /* 0x74 */
    u32 unknown_78;          /* 0x78: see above */
    u8 unknown_7c[0x34];
    struct Entity *target;   /* 0xb0: kind >= 5 */
    struct Projectile *last_projectile; /* 0xb4: the last projectile that hit it */
    struct Entity *attacker; /* 0xb8: the source of the last explosion that hit it (UnitExt.attacker) */
    struct Entity *shot_by;  /* 0xbc: owner of the last tracer hit */
    u8 unknown_c0[0x18];
    Vec3 accel_dir;          /* 0xd8: kind >= 7 (a ZoneAccel's layout) */
    f32 accel_scale;         /* 0xe4: kind >= 7; accel = accel_dir * accel_scale */
    s32 gravity_zone;        /* 0xe8 */
    u8 unknown_ec[0x28];
    u32 value_114;           /* 0x114: kind >= 7 */
} EntityExtBase;

/* Kind data of an entity on the world's list A (kinds 7, 8). */
typedef struct EntityExtA {
    u32 unknown_00;
    struct Entity *hook_next; /* 0x04 */
    u8 unknown_08[0x44];
    u32 attach_mode;         /* 0x4c */
    s32 attach_id;           /* 0x50 */
    s32 grid_on;             /* 0x54 */
    u8 unknown_58[0x18];
    s32 anim_result;         /* 0x70 */
    s32 anim_current;        /* 0x74 */
    u32 unknown_78;
    u8 unknown_7c[0x34];
    struct Entity *target;   /* 0xb0 */
    struct Projectile *last_projectile; /* 0xb4 */
    struct Entity *attacker; /* 0xb8 */
    struct Entity *shot_by;  /* 0xbc */
    u8 unknown_c0[0x18];
    Vec3 accel_dir;          /* 0xd8 */
    f32 accel_scale;         /* 0xe4: accel = accel_dir * accel_scale */
    s32 gravity_zone;        /* 0xe8 */
    u8 unknown_ec[0x28];
    u32 value_114;           /* 0x114 */
    u8 unknown_118[0x8];
    struct Entity *next;     /* 0x120: next entity on list A */
    u32 value_124;           /* 0x124: kind >= 8 (Entity_SetValue124) */
} EntityExtA;

/* Kind data of an entity on the world's list B (kinds 10 to 12). Units (kind >= 7) also have s06.h's UnitExt
 * layout (Entity.ext.unit). */
typedef struct EntityExtB {
    u32 unknown_00;
    struct Entity *hook_next; /* 0x04 */
    u8 unknown_08[0x44];
    u32 attach_mode;         /* 0x4c */
    s32 attach_id;           /* 0x50 */
    s32 grid_on;             /* 0x54 */
    u8 unknown_58[0x18];
    s32 anim_result;         /* 0x70 */
    s32 anim_current;        /* 0x74 */
    u32 unknown_78;
    u8 unknown_7c[0x34];
    struct Entity *target;   /* 0xb0 */
    struct Projectile *last_projectile; /* 0xb4 */
    struct Entity *attacker; /* 0xb8 */
    struct Entity *shot_by;  /* 0xbc */
    u8 unknown_c0[0x18];
    Vec3 accel_dir;          /* 0xd8 */
    f32 accel_scale;         /* 0xe4 */
    s32 gravity_zone;        /* 0xe8 */
    u8 unknown_ec[0x28];
    u32 value_114;           /* 0x114 */
    u8 unknown_118[0xc];
    u32 value_124;           /* 0x124: kind >= 8 (Entity_SetValue124) */
    u8 unknown_128[0x1c];
    s32 value_144;           /* 0x144: UnitExt.meter_shown; > 0 needed by Entity_GetViewField8 */
    s32 value_148;           /* 0x148: > 0 needed by World_UpdateListBViews */
    u32 unknown_14c;
    u32 value_150;           /* 0x150: kind >= 9 */
    u32 unknown_154;
    u32 value_158;           /* 0x158: kind >= 9 (UnitExt.no_rumble) */
    f32 value_15c;           /* 0x15c: Entity_SetValue15C; cleared on detach and by Entity_EndMotion */
    f32 value_160;           /* 0x160: cleared with value_15c */
    u8 unknown_164[0xa8];
    struct CamMountSet *cam_mounts; /* 0x20c: s11.h */
    u8 *cam_view_src;        /* 0x210: its word 0x34 points at the CamView (Entity_GetCamView) */
    u8 unknown_214[0xa0];
    s32 cam_mode;            /* 0x2b4 */
    s32 cam_index;           /* 0x2b8 */
    struct Entity *next;     /* 0x2bc: next entity on list B */
} EntityExtB;

/* Entity.state_flags (s06.h, s19.h, s10.h and s26.h define more bits) */
#define ENTITY_STATE_HALTED 0x02u    /* physics skipped */
#define ENTITY_STATE_ACTIVE 0x04u    /* physics runs only when set */
#define ENTITY_STATE_HALTED_A 0x80u  /* list A also skips these; s04.h's ENTITY_STATE_STEERED for units */

/* Entity.event_flags */
#define ENTITY_EVENT_MOVED 0x01u     /* the body's transform changed this step */
#define ENTITY_EVENT_WOKEN 0x10u     /* the body was woken by Entity_SetBodyAsleep */

typedef struct Entity {
    u32 hit_time;            /* 0x00: g_gameTime when last damaged (ENTITY_HIT_TIME) */
    u8 unknown_04[0x60];
    u32 state_flags;         /* 0x64: ENTITY_STATE_* (here and in s19.h) */
    u32 event_flags;         /* 0x68: ENTITY_EVENT_* (0x10 is s19.h's ENTITY_EVENT_XFORM_SET too) */
    u32 grid_stamp;          /* 0x6c: the grid query that last visited it (ENTITY_GRID_STAMP) */
    u32 unknown_70;
    u32 impact_frame;        /* 0x74: grid frame of the last impact sound (ENTITY_IMPACT_FRAME) */
    u8 *scratch_a;           /* 0x78: mesh-list scratch areas (ENTITY_SCRATCH_* in s01.h) */
    u8 *scratch_shapes;      /* 0x7c */
    u8 *scratch_mesh;        /* 0x80 */
    u32 value_84;            /* 0x84: the 1-based entity id (World_SpawnEntities, Entity_IdText) */
    s32 aim_joint_count;     /* 0x88 */
    struct AimJoint **aim_joints; /* 0x8c: s11.h */
    struct Entity *carrier;  /* 0x90: the entity carrying it; collisions between the two are skipped
                              * (ENTITY_LINK_OTHER in s08.h) */
    RigidBody *carrier_body; /* 0x94 */
    struct Entity *link;     /* 0x98: kinds 7, 8 (ENTITY_LINK, s26.h) */
    struct Entity *snap_rot_from; /* 0x9c */
    struct Entity *snap_pos_from; /* 0xa0 */
    GridNode grid;           /* 0xa4: s19.h */
    const EntityDesc *desc;  /* 0x100 */
    u32 unknown_104;         /* 0x104: script slot, the main script thread; -1 = none (ENTITY_SCRIPT_THREAD, s09.h) */
    RigidBody *body;         /* 0x108: kind >= 7; a (struct Light *) for kind 3 (s19.h) */
    union {
        EntityExtBase *base; /* any kind: the shared fields */
        EntityExtA *a;       /* entities on list A */
        EntityExtB *b;       /* entities on list B */
        UnitExt *unit;       /* units, kind >= 7 (s06.h; ENTITY_UNIT) */
        EntityExtMesh *mesh; /* entities on the mesh list (s01.h) */
    } ext;                   /* 0x10c */
    u8 *vars;                /* 0x110: script variables (byte offsets) */
    EntityFrameFn kind_fn;   /* 0x114: per-kind frame function (ENTITY_KIND_FN, s04.h) */
    EntityFrameFn frame_fn;  /* 0x118: run when state flag 0x10 is set (ENTITY_FRAME_FN, s01.h) */
    EntityMotion motion_prev; /* 0x11c: the last motion, saved by Entity_EndMotion (ENTITY_MOTION_PREV) */
    EntityMotion motion;     /* 0x254: the motion script state (ENTITY_MOTION); for units s25.h reads a
                              * SplineTrack here (ENTITY_TRACK) */
    u32 event_count;         /* 0x38c: pending events (ENTITY_EVENT_COUNT, s01.h) */
    Transform safe_xf;       /* 0x390: list B: body transform of the last frame without a collision */
} Entity;

#endif
