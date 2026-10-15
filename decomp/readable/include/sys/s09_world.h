/* S09 (included by s09.h): the demo player, script threads, the spatial grid set-up from the level's grid
 * description, and the words of other systems' structs S09 reads that they have not declared yet (see
 * requests/S09.md). WORLD_ENTITY_COUNT is in s03.h. */
#ifndef S09_WORLD_H
#define S09_WORLD_H

/* ---- Demo player ---- */

/* The start of a recorded demo (g_demoData). Frames follow it up to (u8 *)demo + size. */
typedef struct DemoHeader {
    u32 size;                /* 0x00: bytes from the header to the end of the frames */
    s32 player_count;        /* 0x04: one record per VIEWPORT_PLAYER viewport per frame */
    u32 unknown_08;
    u32 end_time;            /* 0x0c: g_gameTime of the last frame; the screen fades out DEMO_FADE_MS before */
} DemoHeader; /* 0x10 bytes */

/* A demo frame is: u32 game time, f32 time step, then per player a u32 of DEMO_HAS_* flags and the fields
 * it flags, in DemoPlayer order. A field not in the frame keeps its last value. */
typedef struct DemoPlayer {
    u32 flags;               /* 0x00: DEMO_HAS_* of the last frame */
    f32 stick_x;             /* 0x04: copied to the viewport's PadSlot */
    f32 stick_y;             /* 0x08 */
    f32 trigger;             /* 0x0c */
    f32 trigger_b;           /* 0x10 */
    u32 pressed;             /* 0x14: copied to the viewport's InputMap */
    u32 released;            /* 0x18 */
    u32 held;                /* 0x1c */
} DemoPlayer; /* 0x20 bytes */

#define DEMO_HAS_STICK_X 0x01u
#define DEMO_HAS_STICK_Y 0x02u
#define DEMO_HAS_TRIGGER 0x04u
#define DEMO_HAS_TRIGGER_B 0x08u
#define DEMO_HAS_PRESSED 0x10u
#define DEMO_HAS_RELEASED 0x20u
#define DEMO_HAS_HELD 0x40u
#define DEMO_FADE_MS 2000u

/* ---- Script threads ----
 * The items of the world's SlotPool (g_slotPool, SLOT_ITEM_SIZE bytes each). A thread runs one script blob
 * for an entity; children count against their parent. */
typedef struct ScriptThread {
    u32 flags;               /* 0x00: SCRIPT_THREAD_*; 0 = free slot */
    s32 child_count;         /* 0x04: threads started with this one as parent */
    s32 entity_id;           /* 0x08: the entity the script runs for */
    u32 serial;              /* 0x0c: SlotPool.unknown_14 when started */
    s32 parent;              /* 0x10: parent thread index; SCRIPT_NO_THREAD = none */
    u32 parent_serial;       /* 0x14: the parent's serial (SCRIPT_NO_THREAD when no parent) */
    ScriptCtx ctx;           /* 0x18: the running position (s19.h) */
    const u8 *start;         /* 0x1c: the blob's code */
    const u8 *data;          /* 0x20: blob + data_offset */
    const u8 *end;           /* 0x24: blob + end_offset; ScriptOp_EndThread jumps here */
    u32 unknown_28;
} ScriptThread; /* 0x2c bytes (SLOT_ITEM_SIZE) */

/* A script blob (WORLD_SCRIPT_BLOBS): two offsets from the blob's start, then the code. */
typedef struct ScriptBlob {
    u32 data_offset;         /* 0x00 */
    u32 end_offset;          /* 0x04 */
    u8 code[4];              /* 0x08: variable length */
} ScriptBlob;

#define SCRIPT_THREAD_ACTIVE 0x3u
#define SCRIPT_THREAD_REPLACE 0x4u /* started with SCRIPT_START_REPLACE */

/* Script_StartThread modes. */
#define SCRIPT_START_CHILD 1   /* parent = the given thread; runs its first step now */
#define SCRIPT_START_REPLACE 2 /* takes the given thread's parent; with none, becomes the entity's thread */
#define SCRIPT_START_SIBLING 3 /* takes the given thread's parent; runs its first step now */
#define SCRIPT_NO_THREAD (-1)

/* ENTITY_DESC_SCRIPT_SOURCE values: where the entity's script id is read. */
#define SCRIPT_SOURCE_EXT 0xa7  /* Entity.ext.base + ENTITY_DESC_SCRIPT_VAR */
#define SCRIPT_SOURCE_VARS 0xa8 /* Entity.vars + ENTITY_DESC_SCRIPT_VAR */

/* Words S29 has not declared (requests/S09.md). */
#define WORLD_SCRIPT_BLOBS(w) (*(ScriptBlob ***)((u8 *)(w) + 0x17c)) /* [script id - 1] */
#define WORLD_VALUE_178(w) (*(u32 *)((u8 *)(w) + 0x178))           /* read and ignored by Script_StartThread */
#define ENTITY_SCRIPT_THREAD(e) (*(s32 *)((u8 *)(e) + 0x104))       /* Entity.unknown_104: its main thread */
#define ENTITY_DESC_SCRIPT_VAR(d) (*(const s32 *)((const u8 *)(d) + 0x14)) /* byte offset of the script id; < 0 none */
#define ENTITY_DESC_SCRIPT_SOURCE(d) (*(const u32 *)((const u8 *)(d) + 0x18)) /* SCRIPT_SOURCE_* */

/* ---- Spatial grid set-up ---- */

/* The level's grid description (WorldMemory.occluder_block, GameWorld + 0xc0); Grid_Init copies it into
 * the SpatialGrid. */
typedef struct GridDesc {
    u8 unknown_00[0x1c];
    Vec3 min;                /* 0x1c: SpatialGrid.min */
    Vec3 max;                /* 0x28 */
    Vec3 cell_len;           /* 0x34 */
    Vec3 cell_size;          /* 0x40: 1 / cell_len */
    s32 dim_x;               /* 0x4c */
    s32 dim_y;               /* 0x50 */
    s32 dim_z;               /* 0x54 */
    s32 occluder_count;      /* 0x58: WORLD_OCCLUDER_COUNT (s25.h) */
} GridDesc;

#define WORLD_GRID_DESC(w) (*(GridDesc **)((u8 *)(w) + 0xc0))
/* WorldMemory.unknown_0c8: one byte per grid cell (x fastest): 0xff = every occluder, else a count n
 * followed by n occluder indexes (Grid_LinkOccluders). */
#define WORLD_OCCLUDER_CELLS(w) (*(const u8 **)((u8 *)(w) + 0xc8))
#define GRID_OCCLUDER_CELL_ALL 0xffu
/* The zone records of a level (GameWorld + 0x15c): one per grid object; Zone.unknown_08 is a record's size. */
#define WORLD_ZONES(w) (*(struct Zone **)((u8 *)(w) + 0x15c))

/* Old names of SpatialGrid.link_capacity, links, links_end and link_cursor (s28.h): the grid's link pool,
 * after the cells (Grid_Init). Grid_AllocLink takes the next GRID_LINK_FREE link from the cursor, wrapping at
 * the end. */
#define GRID_LINK_POOL_CAPACITY(g) (*(s32 *)((u8 *)(g) + 0x48))
#define GRID_LINK_POOL(g) (*(GridLink **)((u8 *)(g) + 0x4c))
#define GRID_LINK_POOL_END(g) (*(GridLink **)((u8 *)(g) + 0x50))
#define GRID_LINK_POOL_CURSOR(g) (*(GridLink **)((u8 *)(g) + 0x54))

/* ---- Start-up ---- */

#define GRID_OBJECT_NODE_TYPE 7 /* GridObject.grid.type (World_InitGridObjects) */
#define MESH_UV_ATLAS_PERIOD 1000u /* Mesh_UvAtlasAnim's ms per cycle when g_meshGroupParam is 0 */

#endif
