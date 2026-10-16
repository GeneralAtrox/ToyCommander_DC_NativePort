/* S59: the engine's mesh group iterator and its pad driver (the 4 PadSlots of S09 on the Maple ports).
 *
 * Pads: Lib_InputInit installs the S09 pad hooks (g_padReadFn = Lib_PadReadSlot; g_inputHookFn =
 * Lib_PadRefresh; g_padNameFn = Lib_PadGetName), allocates the slots
 * (Lib_PadAllocPorts), runs pdExecPeripheralServer once and reads the devices (Lib_PadRefresh); it returns 1.
 * A PadSlot's port word (S09, PadSlot.port) holds the address of its entry in g_padPortIds, not the port
 * number: Pad_AllocSlot((u32)&g_padPortIds[i]); readers do *(const u32 *)slot->port.
 * The device record of a port comes from the SDK's pdGetPeripheral(port number); its words used here are in
 * LibPadDevice. */
#ifndef S59_H
#define S59_H

struct Mesh;
struct MeshGroup;

/* ---- Mesh groups ---- */

/* Iterator over the MeshGroups of a Mesh (s17.h). Lib_MeshPartIterBegin: remaining = mesh->total_polys, part =
 * the first group ((u8 *)mesh + mesh->group_offset) when remaining > 0, else NULL; returns part.
 * Lib_MeshPartIterNext: subtracts the current group's tri_count, quad_count and poly_count from remaining and
 * steps past the group's polygon data (sizes in s17.h's MeshGroup comment; MESH_GROUP_UV picks the large
 * ones), or returns NULL when remaining <= 0. */
typedef struct LibMeshPartIter {
    s32 remaining;            /* 0x00: polygons left, counting the current group's */
    struct MeshGroup *part;   /* 0x04: current group; NULL at the end */
    struct Mesh *mesh;        /* 0x08 */
} LibMeshPartIter; /* 0x0c bytes */

/* Polygon data sizes Lib_MeshPartIterNext steps over (bytes), with and without MESH_GROUP_UV (s17.h). */
#define LIB_MESH_TRI_SIZE_UV 36
#define LIB_MESH_QUAD_SIZE_UV 48
#define LIB_MESH_VERT_SIZE_UV 12  /* per vertex of a polygon of any size, after its 4-byte header */
#define LIB_MESH_TRI_SIZE 12
#define LIB_MESH_QUAD_SIZE 16
#define LIB_MESH_VERT_SIZE 4

/* ---- Pads ---- */

#define LIB_PAD_PORTS 4           /* g_padPortIds entries: Maple ports A..D (0, 6, 12, 18) */

/* The device record pdGetPeripheral returns for a port (NULL: none). Only the words the pad driver reads.
 * Lib_PadReadSlot maps the analog words to PadSlot's floats with Math_LerpProgress over 0..255 (the sticks
 * after adding 128) and ors the PAD_STICK_* direction bits into held. */
typedef struct LibPadDevice {
    u8 unknown_00[0x4];
    u32 caps;                 /* 0x04: copied to PadSlot.caps */
    u32 held;                 /* 0x08: PAD_* buttons held (PadSlot.held without the stick bits) */
    u8 unknown_0c[0xc];
    u16 trigger_b;            /* 0x18: analog, 0..255 -> PadSlot.trigger_b */
    u16 trigger;              /* 0x1a: analog, 0..255 -> PadSlot.trigger */
    s16 stick_x;              /* 0x1c: -128..127 -> PadSlot.stick_x (-1 left .. 1 right) */
    s16 stick_y;              /* 0x1e: -128..127 -> PadSlot.stick_y (1 up .. -1 down) */
    u8 unknown_20[0x4];
    const char *name;         /* 0x24: Lib_PadGetName's result */
    u8 unknown_28[0x8];
    const u32 *type;          /* 0x30: points to the device type word copied to PadSlot.type (0 = none) */
} LibPadDevice;

/* PadSlot.held bits Lib_PadReadSlot adds for a stick past two thirds of its range (|value| > 2/3). */
#define PAD_STICK_DOWN 0x20000000u  /* stick_y < -2/3 */
#define PAD_STICK_UP 0x10000000u    /* stick_y > 2/3 */
#define PAD_STICK_LEFT 0x40000000u  /* stick_x < -2/3 */
#define PAD_STICK_RIGHT 0x80000000u /* stick_x > 2/3 */
/* The soft-reset combo: while a pad holds all of these, Lib_PadReadSlot makes it g_padResetSlot (when none is)
 * and sets g_exitRequest bit 0; when that pad lets go, g_padResetSlot = NULL and bit 0 is cleared. Nothing
 * happens while g_exitRequest bit 0 is already set by someone else. */
#define PAD_RESET_COMBO (PAD_B | PAD_A | PAD_START | PAD_Y | PAD_X)

/* Lib_PadRefresh, for each slot from g_pads[3] down to g_pads[0] (port g_padPortIds[3] down to [0]), whose
 * device record exists: type and caps from the device. A nonzero type that Pad_IsCompatible accepts counts the
 * pad (g_padCount, g_padMask) and, unless g_padPrimaryLocked, makes it g_pad; then g_padPrimaryLocked = 1 after
 * the loop. Otherwise type gets PAD_SLOT_ABSENT (s09.h) and, the first time, the slot's buttons, caps, sticks
 * and triggers are cleared. The bit or-ed into g_padMask is a stack word the original never initializes
 * (shifted right once per slot): the harness pins that word to 0 (batch 27), so readable C uses 0.
 * Lib_InputAnyButtonPressed(mask): calls g_inputHookFn (if set) and Pad_PollAll, then for slots 3..0 in use
 * (type nonzero, not PAD_SLOT_ABSENT) with pressed & mask: Pad_PollAll again and returns 1; else 0. */

#endif
