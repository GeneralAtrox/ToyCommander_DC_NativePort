/* S01: world memory setup. The two GameWorld instances (g_sharedWorld, g_levelWorld; g_world points at the
 * current one), their arenas and object pools (WorldMemory, GameWorld + 0xac), the scratch allocator, the
 * scratch sizes of a mesh node, and the per-frame grid node updates. GameWorld, Entity and BodyShape are
 * S29's, MeshNode S17's (both headers come later in types.h): the macros below expand where used. */
#ifndef S01_H
#define S01_H

/* ---- Object pools ----
 * A pool is an array of capacity fixed-size items. In-use items are linked from active (newest first);
 * free_hint is a free item to take before scanning (the lowest freed item, or NULL to scan). Reset: active =
 * NULL, used = 0, free_hint = items, and each item's in-use word and link cleared. */
typedef struct WorldPool {
    void *items;             /* 0x00: Mem_AllocAligned(capacity * item size) */
    void *active;            /* 0x04: first in-use item */
    void *free_hint;         /* 0x08 */
    s32 capacity;            /* 0x0c */
    s32 used;                /* 0x10 */
} WorldPool; /* 0x14 bytes */

/* Items of WorldMemory.pool_a: S10's Projectile (s10.h, declared later; this is its pool view). */
typedef struct WorldItemA {
    u8 unknown_000[0x1b4];
    u32 flags;               /* 0x1b4: 0 = free */
    u8 unknown_1b8[0x8c];
    struct WorldItemA *next; /* 0x244: next in-use item */
} WorldItemA; /* 0x248 bytes */

/* Items of WorldMemory.objects: a mesh placed in the world with its own grid node (World_SpawnObject). */
typedef struct WorldObject {
    u32 unknown_000;
    GridNode grid;           /* 0x004: GRID_NODE_TYPE 6, GRID_NODE_OWNER = the object, xf = the node's */
    u8 unknown_060[0x60];
    u32 in_use;              /* 0x0c0 */
    s32 count;               /* 0x0c4: 1..8 (World_SpawnObject); for a pickup, its type (PICKUP_*, s06.h) */
    u32 value_c8;            /* 0x0c8: for a pickup, the amount (WorldObject_CheckPickup -> Pickup_Apply) */
    u8 node[0x4c];           /* 0x0cc: a MeshNode and its joints word 0x48 (S17's, declared later; use
                              * WORLD_OBJECT_NODE) */
    u8 anim_ctrl[0x938];     /* 0x118: the node's LibAnimCtrl (WORLD_OBJECT_ANIM_CTRL; pose buffers:
                              * ANIM_CTRL_POSE_BUF, s07.h) */
    struct WorldObject *next; /* 0xa50: next in-use object */
} WorldObject; /* 0xa54 bytes */

#define WORLD_OBJECT_NODE(o) ((MeshNode *)(o)->node)
#define WORLD_OBJECT_ANIM_CTRL(o) ((LibAnimCtrl *)(o)->anim_ctrl)
#define WORLD_OBJECT_GRID_TYPE 6
#define WORLD_OBJECT_COUNT_MAX 8

/* GridNode words S19 has not declared: a type and the object that owns the node. */
#define GRID_NODE_TYPE(n) (*(u32 *)((u8 *)(n) + 0x00))
#define GRID_NODE_OWNER(n) (*(void **)((u8 *)(n) + 0x04))

/* The grid callbacks of a WorldObject's node. */
#define GRID_INSERT_OBJECT GridNode_InsertLinks
#define GRID_REMOVE_OBJECT GridNode_RemoveLinks

/* MeshNode words S17 has not declared: flags (0x30; MESH_NODE_POS_SET = the mesh offset was added to the
 * position) and the word at 0x38 (a pointer whose word 0x44 + 8 is the update argument, WorldObject_GetUpdateArg). */
#define MESH_NODE_FLAGS(n) (*(u32 *)((u8 *)(n) + 0x30))
#define MESH_NODE_POS_SET 0x1u
#define MESH_NODE_DATA_38(n) (*(u8 **)((u8 *)(n) + 0x38))

/* Items of WorldMemory.pool_c: S10's Tracer (s10.h, declared later), a mesh moving towards a point, drawn by
 * World_UpdateFrame. Tracer flags: 0x1 pending fire, 0x2 fired (drawn this frame), 0x4 drawn (freed next update).
 * arg_0c/arg_10 are the WeaponDef and its level; rot and unknown_38 are a Transform (pos at 0x38). */
#define WORLD_ITEM_C_PENDING 0x2u   /* Tracer: fired; cleared when drawn */
#define WORLD_ITEM_C_DRAWN 0x4u

typedef struct WorldItemC {
    u32 flags;               /* 0x00: WORLD_ITEM_C_*; 0 = free */
    u8 unknown_04[0x8];
    s32 arg_0c;              /* 0x0c: with arg_10, the arguments of S07's fn_8c0393f2 (returns the mesh id) */
    s32 arg_10;              /* 0x10 */
    Mat3 rot;                /* 0x14 */
    u8 unknown_38[0xc];
    Vec3 pos;                /* 0x44 */
    Vec3 target;             /* 0x50 */
    struct WorldItemC *next; /* 0x5c: next in-use item */
} WorldItemC; /* 0x60 bytes */

/* Shared draw state of the pool C items (g_itemCDraw; S01's fn_8c050fe8 sets it up). */
typedef struct ItemCDraw {
    u8 unknown_00[0x38];
    f32 dist;                /* 0x38: distance moved this frame */
} ItemCDraw;

/* Items of WorldMemory.events: a value queued for an entity (EntityEvent_Post). */
#define ENTITY_EVENT_KIND_A 0x2u    /* flags of an event posted with kind 1 (taken by EntityEvent_TakeA) */
#define ENTITY_EVENT_KIND_B 0x4u    /* kind 3 (EntityEvent_TakeB) */
#define ENTITY_EVENT_ANY_KEY (-1)   /* EntityEvent_Take*: any key */

typedef struct EntityEvent {
    u32 seq;                 /* 0x00: WorldMemory.next_event_seq when queued; the oldest is taken first */
    u32 flags;               /* 0x04: kind + 1; 0 = free */
    struct EntityEvent *next; /* 0x08 */
    u32 mark;                /* 0x0c: cleared by EntityEvent_ClearMarks */
    s32 key;                 /* 0x10 */
    s32 entity_id;           /* 0x14 */
    s32 data;                /* 0x18: returned by EntityEvent_Take* */
} EntityEvent; /* 0x1c bytes */

/* Pending events of an entity (Entity + 0x38c). */
#define ENTITY_EVENT_COUNT(e) (*(u32 *)((u8 *)(e) + 0x38c))

/* The memory a world owns, at GameWorld + 0xac (offsets in comments are GameWorld offsets). */
typedef struct WorldMemory {
    u8 *heap;                /* 0x0ac: the scratch heap (Scratch_Init is given it) */
    u32 unknown_0b0;
    u8 *heap_mark;           /* 0x0b4: heap_cur after World_AllocMeshScratch */
    u8 *heap_cur;            /* 0x0b8 */
    u32 heap_size;           /* 0x0bc */
    struct GridDesc *occluder_block; /* 0x0c0: the level's grid description (S09's GridDesc, WORLD_GRID_DESC);
                              * its word 0x58 is the occluder count (WORLD_OCCLUDER_COUNT, s25.h) */
    struct Occluder *occluders; /* 0x0c4: s25.h (WORLD_OCCLUDERS) */
    const u8 *occluder_cells; /* 0x0c8: occluders + count * OCCLUDER_SIZE: a byte per grid cell
                              * (WORLD_OCCLUDER_CELLS, s09_world.h) */
    struct SpatialGrid *grid; /* 0x0cc: the spatial grid storage (s28.h, WORLD_GRID) */
    u32 grid_size;           /* 0x0d0 */
    struct SceneHeader *scene_data; /* 0x0d4: GHQ entry 0, the base of every scene table offset (s02.h,
                              * WORLD_SCENE_DATA) */
    u8 *buffer_d8;           /* 0x0d8 */
    u8 *buffer_d8_cur;       /* 0x0dc */
    u32 buffer_d8_size;      /* 0x0e0 */
    u8 *buffer_e4;           /* 0x0e4 */
    u8 *buffer_e4_cur;       /* 0x0e8 */
    WorldPool pool_a;        /* 0x0ec: WorldItemA */
    u32 pool_a_extra;        /* 0x100: the number of live mines (PROJECTILE_MINE_COUNT, s10.h); cleared on reset */
    WorldPool objects;       /* 0x104: WorldObject */
    WorldPool pool_c;        /* 0x118: WorldItemC */
    WorldPool events;        /* 0x12c: EntityEvent */
    u32 next_event_seq;      /* 0x140 */
} WorldMemory; /* 0x98 bytes */

#define WORLD_MEMORY(w) ((WorldMemory *)((u8 *)(w) + 0xac))

#define WORLD_SIZE 0x264     /* bytes of a GameWorld; World_Init* clear it */

/* The slot pool of a world (GameWorld + 0x1b0; S09, S23, S03 use its 0x2c-byte items). g_slotPool points at
 * the current world's. */
typedef struct SlotPool {
    u8 *items;               /* 0x00: 0x2c bytes each; first word 0 = free */
    u32 unknown_04;
    void *free_hint;         /* 0x08 */
    s32 used;                /* 0x0c */
    s32 capacity;            /* 0x10 */
    u32 unknown_14;          /* 0x14: the next thread serial (items are S09's ScriptThread) */
} SlotPool; /* 0x18 bytes */

#define SLOT_ITEM_SIZE 0x2c
#define WORLD_SLOT_POOL(w) ((SlotPool *)((u8 *)(w) + 0x1b0))

/* ---- Grid updates ---- */

/* The grid objects of a world: count at GameWorld + 0x154, array at + 0x158. */
typedef struct GridObject {
    u32 unknown_00;
    GridNode grid;           /* 0x04 */
    struct Zone *zone;       /* 0x60: s10_fx.h (ZONE_OF) */
} GridObject; /* 0x64 bytes */

#define WORLD_GRID_OBJECT_COUNT(w) (*(s32 *)((u8 *)(w) + 0x154))
#define WORLD_GRID_OBJECTS(w) (*(GridObject **)((u8 *)(w) + 0x158))

/* A list of entities whose grid node is updated each frame: head at GameWorld + 0x1ec, enabled when the
 * word at + 0x1f4 is nonzero; linked through their kind data (Entity.ext.base). */
#define WORLD_GRID_LIST(w) (*(struct Entity **)((u8 *)(w) + 0x1ec))
#define WORLD_GRID_LIST_ON(w) (*(u32 *)((u8 *)(w) + 0x1f4))
#define ENTITY_EXT_GRID_ON(x) (*(s32 *)((u8 *)(x) + 0x54))     /* > 0: update the grid node */
#define ENTITY_EXT_GRID_NEXT(x) (*(struct Entity **)((u8 *)(x) + 0x78))

/* The mesh list: entities with up to five meshes, head at GameWorld + 0x204, used when the word at + 0x20c is
 * nonzero; linked through their kind data (EntityExtMesh). World_AllocMeshScratch gives each its scratch areas. */
#define WORLD_MESH_LIST(w) (*(struct Entity **)((u8 *)(w) + 0x204))
#define WORLD_MESH_LIST_ON(w) (*(u32 *)((u8 *)(w) + 0x20c))

typedef struct EntityExtMesh {
    u8 unknown_00[0x58];
    s32 mesh_ids[5];         /* 0x58: World_GetMesh ids; <= 0 none */
    u8 unknown_6c[0x54];
    struct Entity *next;     /* 0xc0 */
} EntityExtMesh;

/* The scratch areas World_AllocMeshScratch gives a mesh-list entity (on the Entity itself, not its kind data):
 * the largest MeshNode_GetScratchSizeA, MeshNode_GetShapesSize and MeshNode_GetScratchSize (S17) of its meshes;
 * NULL when that size is 0. */
#define ENTITY_SCRATCH_A(e) (*(u8 **)((u8 *)(e) + 0x78))
#define ENTITY_SCRATCH_SHAPES(e) (*(u8 **)((u8 *)(e) + 0x7c))
#define ENTITY_SCRATCH_MESH(e) (*(u8 **)((u8 *)(e) + 0x80))

/* A per-frame callback of a mesh-list entity (Entity + 0x118), run by World_RunMeshListCallbacks when the
 * entity has state flag 0x10. */
typedef void (*EntityFrameFn)(struct Entity *entity);
#define ENTITY_FRAME_FN(e) (*(EntityFrameFn *)((u8 *)(e) + 0x118))
#define ENTITY_STATE_FRAME_FN 0x10u

/* GridNode.cells[0] when the node is not in the grid. */
#define GRID_CELL_NONE (-1)

/* Phases passed to S27's Entity_UpdateMesh around an entity's grid update (AFTER: relight). */
#define ENTITY_GRID_PHASE_BEFORE 1
#define ENTITY_GRID_PHASE_AFTER 2

/* ---- Mesh nodes (S17's MeshNode: Transform, flags 0x30, Mesh *mesh 0x34; S29's RigidBody starts the same) ---- */

/* MeshNode_Update parts. */
#define MESH_UPDATE_A 0x1u       /* S27's MeshNode_PoseJoints: writes into the scratch area (node + 0x48) */
#define MESH_UPDATE_B 0x2u       /* S27's MeshNode_UpdateShapes */
#define MESH_UPDATE_C 0x4u       /* S25's MeshNode_CullToFrustum */
#define MESH_UPDATE_ALL 0x7u

/* Mesh words S17 has not declared (S29 calls the same data BodyModel): the main BodyShape's byte offset
 * (BodyModel.shape_offset), a count of 0x34-byte items, the extra shapes (count, byte offset from the mesh),
 * and a count of 0x30-byte items. */
#define MESH_SHAPE_OFFSET(m) (*(u32 *)((u8 *)(m) + 0x04))
#define MESH_COUNT_18(m) (*(s32 *)((u8 *)(m) + 0x18))
#define MESH_SHAPE_COUNT(m) (*(s32 *)((u8 *)(m) + 0x38))
#define MESH_SHAPES_OFFSET(m) (*(u32 *)((u8 *)(m) + 0x3c))
#define MESH_COUNT_40(m) (*(s32 *)((u8 *)(m) + 0x40))
#define MESH_ITEM_18_SIZE 0x34
#define MESH_ITEM_40_SIZE 0x30

/* BodyShape sizes by type (BodyShape_GetSize). */
#define BODY_SHAPE_SIZE_BOX 0x50
#define BODY_SHAPE_SIZE_SPHERE 0x14
#define BODY_SHAPE_SIZE_2 0x34
#define BODY_SHAPE_SIZE_3 0xbc
#define BODY_SHAPE_SIZE_OTHER 4

/* ---- Vectors ---- */

/* Two vectors side by side (stride 0x18); Vec3Pair_ScaleFirst scales the first of each. */
typedef struct Vec3Pair {
    Vec3 first;              /* 0x00 */
    Vec3 second;             /* 0x0c */
} Vec3Pair;

#endif
