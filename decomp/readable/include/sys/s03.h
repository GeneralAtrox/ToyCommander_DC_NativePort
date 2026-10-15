/* S03: entity spawning (layers, kind setup, world entity lists), animation start-up, the script statement
 * runner and its switch, entity queries by id, and the front end's level records and menu bindings. */
#ifndef S03_H
#define S03_H

/* s03.h comes after s15.h in types.h: it may use Entity, RigidBody, GameWorld, Viewport, UnitExt, UnitDef,
 * UnitSlots, MeterAnim, RampedValue, WeaponSlot, MeshNode and the s01/s10/s19/s20 types by value. AimNode,
 * AimJoint (s11.h) and WheelSpin, RateCounter (s04.h) come later: only through struct tags here. */

/* Entity ids count from 1: ENTITY_NONE (0) is no entity and ENTITY_SELF (-1) is g_currentEntityId (s19.h).
 * Entity.value_84 is the entity's id, Entity.unknown_104 its script slot (-1 = none; see S03.md). */

/* ---- Entity layers ----
 * An entity is built from the layers its EntityDesc lists, each of one kind (a kind-10 unit also has a kind-9
 * layer, which puts it on list B). Each layer has a definition shared by all entities using it (GameWorld word
 * 0x174) holding a kind-data template, a variables template and a start script, in that order after the def. */
typedef struct EntityLayerDef {
    s32 kind;                /* 0x00: 1..12 (ENTITY_KIND_*) */
    u32 unknown_04;
    u32 aim_joint_vars;      /* 0x08: byte offset into Entity.vars where its AimJoints start */
    s32 aim_joint_count;     /* 0x0c */
    u32 unknown_10;
    u32 data_offset;         /* 0x14: byte offset of the kind-data template from the def */
    u32 data_size;           /* 0x18: bytes; the variables template follows the kind data */
    u32 vars_size;           /* 0x1c: bytes; the start script (Script_Run) follows the variables */
} EntityLayerDef; /* followed by aim_joint_count u32 byte offsets (LAYER_DEF_AIM_JOINT_OFFSETS) */

/* The aim joint offsets after a def: each is added to vars + aim_joint_vars to give an AimJoint. */
#define LAYER_DEF_AIM_JOINT_OFFSETS(d) ((const u32 *)((const EntityLayerDef *)(d) + 1))

/* One layer of an entity; the array follows the Entity (ENTITY_LAYERS), EntityDesc layer_count of them. */
typedef struct EntityLayer {
    const EntityLayerDef *def; /* 0x00 */
    s32 kind;                /* 0x04: def->kind */
    u8 *data;                /* 0x08: this layer's copy of the kind data (inside Entity.ext) */
    u8 *vars;                /* 0x0c: this layer's copy of the variables */
} EntityLayer; /* 0x10 bytes */

#define ENTITY_CORE_SIZE 0x3c0   /* bytes of an Entity before its layers (World_SpawnEntities clears them) */
#define ENTITY_LAYERS(e) ((EntityLayer *)((u8 *)(e) + ENTITY_CORE_SIZE))

/* EntityDesc words past kind (S29 owns EntityDesc; see S03.md). layer_ids are 1-based GameWorld layer def ids. */
#define ENTITY_DESC_EXT_SIZE(d) (*(const u32 *)((const u8 *)(d) + 0x04))    /* kind data bytes; vars follow */
#define ENTITY_DESC_LAYER_COUNT(d) (*(const s32 *)((const u8 *)(d) + 0x0c))
#define ENTITY_DESC_SCRIPT_OFFSET(d) (*(const u32 *)((const u8 *)(d) + 0x10)) /* the entity's start script */
#define ENTITY_DESC_LAYER_IDS(d) ((const s32 *)((const u8 *)(d) + 0x1c))

/* GameWorld words used to spawn entities (S29 owns GameWorld; see S03.md). */
#define WORLD_ENTITY_COUNT(w) (*(s32 *)((u8 *)(w) + 0xa4))
#define WORLD_ENTITY_DESCS(w) (*(const EntityDesc ***)((u8 *)(w) + 0xa8))   /* [id - 1] */
#define WORLD_LAYER_DEFS(w) (*(const EntityLayerDef ***)((u8 *)(w) + 0x174)) /* [layer id - 1] */
#define WORLD_UNIT_DEFS(w) (*(UnitDef ***)((u8 *)(w) + 0x184))              /* [unit def id - 1] */
#define WORLD_ANIMS(w) (*(void ***)((u8 *)(w) + 0x1dc))                     /* World_GetAnim */

/* EntityBody_Clear: bytes of Entity.body by kind (kinds 2 and 4 a Transform, 3 an Emitter, 5 and 6 a MeshNode
 * and three words, 7 to 9 a RigidBody, 10 to 12 a UnitBodyK10/K11/K12). */
#define ENTITY_BODY_SIZE_KIND1 0x4
#define ENTITY_BODY_SIZE_XFORM 0x30
#define ENTITY_BODY_SIZE_EMITTER 0x100
#define ENTITY_BODY_SIZE_MESH 0x54
#define ENTITY_BODY_SIZE_RIGID 0x118
#define ENTITY_BODY_SIZE_K10 0x144
#define ENTITY_BODY_SIZE_K11 0x14c
#define ENTITY_BODY_SIZE_K12 0x140

/* EntityDesc.kind / EntityLayerDef.kind values not named elsewhere (ENTITY_KIND_LIGHT 3 is in s19.h,
 * ENTITY_KIND_STATIC 5 in s08.h). */
#define ENTITY_KIND_HOOK 1       /* on the world's hook list */
#define ENTITY_KIND_XFORM 2      /* body is a Transform */
#define ENTITY_KIND_CALLBACK 4   /* runs its frame function each frame */
#define ENTITY_KIND_PICKUP 6
#define ENTITY_KIND_PHYSICS 7    /* list A */
#define ENTITY_KIND_TARGET 8     /* has a team; Entity_FindNearestEnemy */
#define ENTITY_KIND_UNIT 9       /* list B */
#define ENTITY_KIND_UNIT_K10 10
#define ENTITY_KIND_UNIT_K11 11
#define ENTITY_KIND_UNIT_K12 12

/* ---- World entity lists (EntityList, s29_world.h) ---- */
#define WORLD_LIST_GRID(w) ((EntityList *)((u8 *)(w) + 0x1ec))    /* kind 3: GameWorld.grid_list, ext word 0x78 */
#define WORLD_LIST_HOOKS(w) ((EntityList *)((u8 *)(w) + 0x1f8))   /* kind 1: hook_list, ext.base->hook_next */
#define WORLD_LIST_MESH(w) ((EntityList *)((u8 *)(w) + 0x204))    /* kind 5: mesh_list, ext.mesh->next */
#define WORLD_LIST_PICKUPS(w) ((EntityList *)((u8 *)(w) + 0x210)) /* kind 6: PickupExt.next */
#define WORLD_LIST_A(w) ((EntityList *)((u8 *)(w) + 0x21c))       /* kind 7: ext.a->next */
#define WORLD_LIST_K8(w) ((EntityList *)((u8 *)(w) + 0x228))      /* kind 8: ENTITY_EXT_NEXT_K8 */
#define WORLD_LIST_B(w) ((EntityList *)((u8 *)(w) + 0x234))       /* kind 9: ext.b->next */
#define WORLD_LIST_K10(w) ((EntityList *)((u8 *)(w) + 0x240))     /* ENTITY_EXT_NEXT_K10 */
#define WORLD_LIST_K11(w) ((EntityList *)((u8 *)(w) + 0x24c))     /* ENTITY_EXT_NEXT_K11 */
#define WORLD_LIST_K12(w) ((EntityList *)((u8 *)(w) + 0x258))     /* ENTITY_EXT_NEXT_K12 */

/* Kind and frame functions (Entity.kind_fn, Entity.frame_fn) and a grid hook that spawning stores; the others
 * are Entity_FrameKind4..11 (S04), Unit_Draw (S10), GridNode_RemoveLightLinks, GRID_INSERT_OBJECT and
 * GRID_REMOVE_OBJECT (S01). Entity_FrameKind12 takes (e, f32 step in fr8), hence its cast. */
#define ENTITY_KIND_FN_HOOK FrontEnd_KindFn         /* S07: kind 1 */
#define ENTITY_FRAME_FN_HOOK FrontEnd_FrameFn       /* S07: kind 1 */
#define ENTITY_FRAME_FN_BODY Entity_DrawBody        /* S07: kinds 5, 7, 8 */
#define ENTITY_FRAME_FN_PICKUP Entity_DrawPickup    /* S07: kind 6 */
#define ENTITY_KIND_FN_K12 ((EntityFrameFn)Entity_FrameKind12) /* S12: kind 12 */
#define GRID_INSERT_LIGHT GridNode_InsertLightLinks /* S09: kind 3 */

/* Entity.state_flags bits set by S03 only (the others are in s04.h, s06.h, s19.h, s29_entity.h). */
#define ENTITY_STATE_FLAG_800000 0x00800000u   /* Entity_SetFlag800000; kind 5 sets it from its kind data */
#define ENTITY_STATE_FLAG_10000000 0x10000000u /* Entity_SetFlag10000000; every kind 10 has it at spawn; enables
                                                * righting (Unit_StepK10Physics, s12.h) */

#include "s03_spawn.h"

/* ---- Animation start-up ----
 * World_GetAnim ids count from 1; RES_SHARED_ID (s20.h) picks g_sharedWorld's table. With
 * ENTITY_STATE_POSE_ANIM the body's control word holds a LibAnimCtrl, with ENTITY_STATE_POSE_STATIC a
 * LibPoseMixer, with ENTITY_STATE_POSE_DIRECT a JointPose array (s04.h). */
#define ENTITY_POSE_COUNT 30         /* JointPoses of a POSE_DIRECT entity (744 bytes) */
#define LIB_ANIM_CTRL_SIZE 0x938     /* sdk_lib.h's LibAnimCtrl */
#define LIB_POSE_MIXER_SIZE 0x147c   /* sdk_lib.h's LibPoseMixer */

/* LibAnimCtrl words Body_SetAnimFrame and Body_SetAnimStopped use (the type is opaque in sdk_lib.h). */
#define ANIM_CTRL_FLAGS(c) (*(u32 *)(c))                          /* ANIM_CTRL_* */
#define ANIM_CTRL_MOTION(c) (*(const u8 **)((u8 *)(c) + 0x5c))    /* its word 4 is the frame count */
#define ANIM_CTRL_BLEND(c) (*(u32 *)((u8 *)(c) + 0x930))
#define ANIM_CTRL_PLAYING 0x8u
#define ANIM_CTRL_STOPPED 0x10u

/* LibPoseMixer words Body_UpdateStaticPose uses (the type is opaque in sdk_lib.h). */
#define POSE_MIXER_FRAME(m) (*(u32 *)((u8 *)(m) + 0x2ec))     /* min(POSE_MIXER_FRAME_MAX, model word 0x18) */
#define POSE_MIXER_FRAME_MAX(m) (*(u32 *)((u8 *)(m) + 0x2f0))

/* UnitDef.flags bits (more in s15.h, s04.h, s10.h). A pose anim is the first word UnitDef word 0x50 or 0x90
 * points at. UNIT_DEF_UNARMED (0x1) also gives the unit HUD item slots (UnitSlots.items). */
#define UNIT_DEF_STATIC_POSE 0x00002u    /* Unit_GetStaticPoseAnim: *UNIT_DEF_STATIC_POSE_ANIM */
#define UNIT_DEF_HAS_MOTOR_SOUND 0x00004u /* UnitDef.motor_sound; Unit_InitSlots gives UnitSlots.motor_sound a
                                          * cleared word */
#define UNIT_DEF_HAS_TURN_SOUND 0x00010u  /* UnitDef.turn_sound; ... and UnitSlots.turn_sound */
#define UNIT_DEF_SLOT_2C UNIT_DEF_HAS_MOTOR_SOUND /* old names */
#define UNIT_DEF_SLOT_30 UNIT_DEF_HAS_TURN_SOUND
#define UNIT_DEF_POSE_90 0x20000u        /* Unit_GetPose90Anim: *UNIT_DEF_POSE_90_ANIM */
#define UNIT_DEF_STATIC_POSE_ANIM(d) (*(const s32 **)((const u8 *)(d) + 0x50))
#define UNIT_DEF_POSE_90_ANIM(d) (*(const s32 **)((const u8 *)(d) + 0x90))

/* ---- Scripts ----
 * A statement is a 16-bit opcode (2-byte aligned) indexing g_scriptStmtOps; its handler reads its operands
 * with Script_EvalInt/Script_EvalFloat and returns 1 to stop Script_Run (yield) or 0 to go on. Each running
 * script owns a slot in g_slotPool (ScriptSlot); Script_Run's slot is -1 for a start script. */
typedef s32 (*ScriptStmtOp)(ScriptCtx *ctx, s32 slot);
#define SCRIPT_STMT_OP_COUNT 162     /* g_scriptStmtOps entries (0x8c0a57d4..0x8c0a5a5c) */

/* A switch statement: SCRIPT_SWITCH_INT (or anything else: a float switch), the value expression, then cases:
 * SCRIPT_TAG_CASE, a 4-byte aligned skip (bytes from the skip word to the next case), a comparator opcode
 * (g_scriptCase*Ops[op - SCRIPT_CASE_OP_BASE]) and the case expression, then the case's statements. */
typedef s32 (*ScriptCaseIntFn)(ScriptCtx *ctx, s32 value);
typedef s32 (*ScriptCaseFloatFn)(ScriptCtx *ctx, f32 value);
#define SCRIPT_TAG_CASE 0xa2
#define SCRIPT_CASE_OP_BASE 0xaf
#define SCRIPT_CASE_OP_COUNT 6       /* eq, ne, value >, value >=, value <, value <= */
#define SCRIPT_SWITCH_INT 0xc4

/* A script slot: g_slotPool->items as an array (SCRIPT_SLOTS), SLOT_ITEM_SIZE bytes each. */
typedef struct ScriptSlot {
    u32 flags;               /* 0x00: SCRIPT_SLOT_*; 0 = free */
    s32 waiters;             /* 0x04: Slot_RunTriggers does nothing while 0 */
    s32 entity_id;           /* 0x08 */
    s32 channel;             /* 0x0c: slots whose listen_key equals it run their event script */
    s32 parent;              /* 0x10: -1 = none */
    s32 listen_key;          /* 0x14 */
    const u8 *pc;            /* 0x18: where the script goes on */
    u32 unknown_1c;
    const u8 *start_pc;      /* 0x20: ScriptOp_Restart goes back here */
    const u8 *event_pc;      /* 0x24: run by Slot_RunTriggers */
    u32 unknown_28;
} ScriptSlot; /* SLOT_ITEM_SIZE (0x2c) bytes */

#define SCRIPT_SLOT_USED 0x1u
#define SCRIPT_SLOT_PENDING 0x4u
#define SCRIPT_SLOTS() ((ScriptSlot *)g_slotPool->items)

/* ---- Front end: level records ----
 * Record_Setup fills one record per level (group * 8 + index - 1; group 9 is stored as group 8 index 2). */
#define RECORD_COUNT 88
#define RECORD_GROUPS_PER_ROW 8
#define RECORD_BODY_COUNT 4
#define RECORD_SCORE_COUNT 5
#define RECORD_TIME_DEFAULT 600000   /* times[1..4] (and times[0] for levels without a par time) */
#define RECORD_NAME_LEN 4            /* three characters and a NUL; "..." by default */
#define RECORD_TEXT_LEVEL_NAME 430   /* g_textStrings[RECORD_TEXT_LEVEL_NAME + group]: the first name */

typedef struct LevelRecord {
    s32 value_00;            /* 0x00 */
    s32 value_04;            /* 0x04 */
    SpriteTexture *icon;     /* 0x08: Texture_Get(icon id, 20) when the id is > 0 */
    u32 unknown_0c;
    RigidBody *bodies[RECORD_BODY_COUNT]; /* 0x10: Record_BindBodies */
    u32 unknown_20;
    s32 times[RECORD_SCORE_COUNT]; /* 0x24: best times; times[0] starts as the par time */
    char names[RECORD_SCORE_COUNT][RECORD_NAME_LEN]; /* 0x38 */
    s32 par_time;            /* 0x4c */
} LevelRecord; /* 0x50 bytes */

/* ---- Front end: menu bindings ---- */

/* g_menuItems (Menu_SetItem). */
#define MENU_ITEM_COUNT 10
typedef struct MenuItem {
    s32 text_id;             /* 0x00: index into g_textStrings */
    RigidBody *body;         /* 0x04: MenuObj_Bind */
    void *anim;              /* 0x08: World_GetAnim; NULL for anim id <= 0 */
    s32 angle;               /* 0x0c: g_menuItemAngles[index] */
    u32 unknown_10;
} MenuItem; /* 0x14 bytes */

/* The two animated menu figures (g_menuActors). */
typedef struct MenuActors {
    s32 x;                   /* 0x00: screen position (Menu_SetActorPos) */
    s32 y;                   /* 0x04 */
    RigidBody *body_a;       /* 0x08: Menu_BindSlot MENU_SLOT_ACTOR_A */
    RigidBody *body_b;       /* 0x0c: MENU_SLOT_ACTOR_B */
    void *anim_a;            /* 0x10 */
    void *anim_b;            /* 0x14 */
    u8 ctrl_a[LIB_ANIM_CTRL_SIZE]; /* 0x18: a LibAnimCtrl */
    u8 ctrl_b[LIB_ANIM_CTRL_SIZE]; /* 0x950: a LibAnimCtrl */
} MenuActors;

#define MENU_FLAG_ACTOR_POS 0x20u    /* g_menuFlags: Menu_SetActorPos was called */

/* Menu_BindSlot slots: a copy of the entity's mesh in g_menuIconNodes[slot - MENU_SLOT_ICON_FIRST], or its body
 * in one of the menu globals. */
#define MENU_SLOT_ICON_FIRST 0x0e
#define MENU_SLOT_ICON_LAST 0x28
#define MENU_ICON_COUNT 27
#define MENU_SLOT_ACTOR_A 0x29       /* g_menuActors.body_a */
#define MENU_SLOT_ACTOR_B 0x2a       /* g_menuActors.body_b */
#define MENU_SLOT_BODY_2D 0x2d       /* g_menuSlotBody2D, placed at MENU_PLACED_X, MENU_PLACED_Y, 0 */
#define MENU_SLOT_LIST_FIRST 0x3f    /* 0x3f..0x46: g_menuSlotBodies[slot - 0x3f] */
#define MENU_SLOT_LIST_LAST 0x46
#define MENU_SLOT_LIST_COUNT 8
#define MENU_SLOT_BODY_67 0x67       /* g_menuSlotBody67, placed */
#define MENU_SLOT_BODY_70 0x70       /* g_menuSlotBody70, placed */
#define MENU_SLOT_MENU_3 0x77        /* g_menuBodies[3] */
#define MENU_SLOT_MENU_4 0x78        /* g_menuBodies[4] */
#define MENU_SLOT_LAST 0x78
#define MENU_PLACED_X (-85.0f)
#define MENU_PLACED_Y (-130.0f)
#define MENU_BODY_COUNT 5

/* A static copy of an entity's mesh shown in the menu. */
typedef struct MenuIconNode {
    MeshNode node;           /* 0x00: identity rotation, flags MESH_NODE_CULL, mesh = the body's model */
    u32 unknown_48;
} MenuIconNode; /* 0x4c bytes */

/* Unit stats kept between the scenes of a group-9 level: SavedUnitStats (s29_world.h), Viewport.saved_stats. */
#define VIEWPORT_SAVED_STATS(vp) ((SavedUnitStats *)((u8 *)(vp) + 0x258))

/* g_playerLayout values (World_SpawnEntities, level world only): from g_playerUnitMask, the players with a
 * controlled unit (bit UNIT_PLAYER_INDEX). */
#define PLAYER_LAYOUT_NONE 0
#define PLAYER_LAYOUT_ONE 1          /* mask 0x1 */
#define PLAYER_LAYOUT_FOUR 4         /* mask 0xf */

#endif
