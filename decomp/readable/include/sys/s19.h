/* S19: the script expression evaluator and script ops, entity setters used by scripts (position, rotation,
 * lights, attachment), world locators and script variables, and the entity grid node. Entities and GameWorld
 * are S29's (s29.h): this header uses them by pointer only. Vec3, Mat3 and Transform are in common.h. */
#ifndef S19_H
#define S19_H

struct Entity;
struct Transform;

/* ---- Script expressions ----
 * An expression is a tree of 16-bit opcodes, each at a 2-byte aligned address. Script_EvalInt and
 * Script_EvalFloat read one opcode and jump to its handler in g_scriptIntOps/g_scriptFloatOps
 * (index = opcode - SCRIPT_OP_BASE); a handler evaluates its operands by calling them again. */
typedef struct ScriptCtx {
    const u8 *pc;        /* the next opcode (aligned up to 2 bytes before each read) */
} ScriptCtx;

typedef s32 (*ScriptIntOp)(ScriptCtx *ctx);
/* How Script_EvalInt tail-calls a g_scriptIntOps entry: ctx in r4 and its own copy of ctx still in r5. No entry
 * reads r5; the judge compares it (decision 8). */
typedef s32 (*ScriptIntOpTail)(ScriptCtx *ctx, ScriptCtx *ctx_r5);
typedef f32 (*ScriptFloatOp)(ScriptCtx *ctx);
#define SCRIPT_FLOAT_OP_COUNT 31  /* g_scriptFloatOps entries (0x8c0a5598..0x8c0a5614) */
#define SCRIPT_INT_OP_COUNT 100   /* g_scriptIntOps entries (0x8c0a5614..0x8c0a57a4; the case comparators follow) */

#define SCRIPT_OP_BASE 0xa3
#define SCRIPT_OP_ENTITY_VAR 0xa8  /* operands: entity id, byte offset into the entity's variables */
#define SCRIPT_OP_GLOBAL_VAR 0xaa  /* operand: byte offset into the world's global variables */
#define SCRIPT_OP_ADD 0xab
#define SCRIPT_OP_NEG 0xb5
#define SCRIPT_OP_OR 0xc5          /* both operands are always evaluated */
#define SCRIPT_OP_AND 0xc6         /* both operands are always evaluated */

/* Argument types of Script_SkipNamedArg. */
#define SCRIPT_ARG_NONE 0
#define SCRIPT_ARG_INT 1           /* 3, 4 and 5 are read as ints too */
#define SCRIPT_ARG_FLOAT 2

/* ---- Entity ids ----
 * Entities are addressed by a 1-based id: g_world->entities[id - 1]. ENTITY_SELF means g_currentEntityId;
 * 0 means none (setters do nothing). */
#define ENTITY_NONE 0
#define ENTITY_SELF (-1)

/* Minimum EntityDesc.kind for each setter: the kind data (Entity.ext) grows with the kind. */
#define ENTITY_KIND_MIN_ATTACH 2   /* Entity_AttachTo, Entity_Detach, Entity_SetRot*, Entity_SetPos* */
#define ENTITY_KIND_LIGHT 3        /* Entity.body is a Light */
#define ENTITY_KIND_MIN_TARGET 5   /* Entity_IsTargeting */
#define ENTITY_KIND_MIN_ACCEL 7    /* Entity_SetAccelDir, Entity_SetAccelScale, Entity_SetValue114, Entity_SetFlag200 */
#define ENTITY_KIND_MIN_158 9      /* Entity_SetValue158 */

/* Entity.state_flags bits set by S19 (S29 defines the others). */
#define ENTITY_STATE_NO_GRID 0x10u      /* Entity_SetRot*: the grid node is not updated */
#define ENTITY_STATE_FLAG_200 0x200u    /* Entity_SetFlag200 */
#define ENTITY_STATE_CHANGED 0x400u     /* set after a light or ext change */
#define ENTITY_STATE_ATTACHED 0x80000u  /* Entity_AttachTo */

/* Entity.event_flags bit set when the rotation or position was changed by a script. */
#define ENTITY_EVENT_XFORM_SET 0x10u

/* ---- Entity grid node ----
 * Links an entity's transform into a spatial grid. The node is at Entity + 0xa4 and fills it up to 0x100. */
typedef struct GridNode {
    u32 type;                        /* 0x00: GRID_NODE_TYPE (s01.h); GRID_NODE_ENTITY.. values in s25.h */
    void *owner;                     /* 0x04: GRID_NODE_OWNER: the object the node belongs to */
    s32 cells[6];                    /* grid range the node is in (GRID_NODE_RANGE); cells[0] = -1: not in the grid */
    struct Transform *xf;            /* 0x20: the transform followed */
    f32 cached_xf[12];               /* 0x24: copy of *xf (a Transform) at the last update */
    void (*insert)(const s32 *cells, struct GridNode *node); /* 0x54 */
    void (*remove)(struct GridNode *node);                   /* 0x58 */
} GridNode; /* 0x5c bytes */

/* GridNode.cells as the GridRange (s28.h) that GridNode_GetCellRange fills: min x/y/z, then max x/y/z. */
#define GRID_NODE_RANGE(n) ((struct GridRange *)(n)->cells)

/* ---- Lights ----
 * Entity.body of a kind-3 entity, and the nodes of S25's g_lightList. Cone values are squared tangents of half
 * angles, range values squared distances. S15's Emitter starts with a Light; S08's LightExt (s08.h) is the
 * kind data (Entity.ext) of a light entity. */
#define LIGHT_ON 0x80000000u         /* Light.flags; LIGHT_DIRECTIONAL and LIGHT_SPOT (s25.h) are other bits */

typedef struct Light {
    Transform xform;                 /* 0x00: position and orientation in the world */
    u32 flags;                       /* 0x30: LIGHT_ON */
    ColorRgbF color;                 /* 0x34: LIGHT_COLOR (s25.h); Entity_SetLightColor */
    f32 cone_inner_sq;               /* 0x40 */
    f32 cone_outer_sq;               /* 0x44 */
    f32 cone_range;                  /* 0x48: cone_outer_sq - cone_inner_sq */
    f32 near_sq;                     /* 0x4c */
    f32 far_sq;                      /* 0x50 */
    f32 inv_depth_range;             /* 0x54: 1 / (far_sq - near_sq), or 0 */
    Vec3 view_pos;                   /* 0x58: LIGHT_VIEW_POS: position in view space (S25's light setup) */
    Vec3 view_dir;                   /* 0x64: LIGHT_VIEW_DIR: direction in view space */
    struct Light *next;              /* 0x70: LIGHT_NEXT: the next light on g_lightList */
} Light; /* 0x74 bytes, but Light_Init clears 0x100: every Light sits at the start of a 0x100-byte object (S15's
          * Emitter, S07's LightBlock), and a light on the stack or in a global must be a LightBlock, or the clear
          * runs over the next 0x8c bytes (the original frames keep 0x100 per stack light) */

/* ---- Entity references ---- */
#define ENTITY_REF_SET 0x8u

/* A reference to an entity, set by EntityRef_Set. */
typedef struct EntityRef {
    u32 flags;                       /* ENTITY_REF_SET */
    struct Entity *entity;
} EntityRef;

#endif
