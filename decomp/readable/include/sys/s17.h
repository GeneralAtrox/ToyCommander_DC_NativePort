/* S17: mesh drawing (materials, polygon groups, vertex lighting, modifier volumes), PVR header submit. */
#ifndef S17_H
#define S17_H

/* PvrPolyHeader and SpriteTexture are in s18_sprite.h (included after this header): use them by pointer. */
struct PvrPolyHeader;
struct SpriteTexture;

/* ---- PowerVR header bits used by PvrHeader_Submit and PvrHeader_InitSprite ---- */

/* PCW list type (bits 24-26); PvrHeader_Submit clears the two bits below and sets one of them. */
#define PVR_PCW_LIST_BITS 0x06000000u
#define PVR_PCW_LIST_TRANSLUCENT 0x02000000u
#define PVR_PCW_LIST_PUNCHTHROUGH 0x04000000u

/* TSP blend factors and the texture shading instruction. */
#define PVR_TSP_SRC_MASK 0xe0000000u
#define PVR_TSP_SRC_SRC_ALPHA 0x80000000u
#define PVR_TSP_DST_MASK 0x1c000000u
#define PVR_TSP_DST_INV_SRC_ALPHA 0x14000000u
#define PVR_TSP_SHADING_MASK 0x000000c0u
#define PVR_TSP_SHADING_DECAL 0x00000000u
#define PVR_TSP_SHADING_MODULATE 0x00000040u
#define PVR_TSP_SHADING_DECAL_ALPHA 0x00000080u
#define PVR_TSP_SHADING_MODULATE_ALPHA 0x000000c0u

/* Alpha classes PvrHeader_Submit combines (bitwise AND) to pick the list. */
#define PVR_ALPHA_TRANSLUCENT 1
#define PVR_ALPHA_PUNCHTHROUGH 2
#define PVR_ALPHA_OPAQUE 3

/* g_pvrListType: the display list the current polygons go to (Lib_VtxListSelect*). It takes the values of
 * SpriteTexture.has_alpha too. */
#define PVR_LIST_OPAQUE 0
#define PVR_LIST_PUNCHTHROUGH 1
#define PVR_LIST_TRANSLUCENT 2

/* ---- Materials ---- */

/* Material.flags: which values the material sets. A material override (g_materialOverride) blends only the
 * values whose flag it has, by g_materialOverrideWeight. */
#define MATERIAL_COLOR0 0x01u
#define MATERIAL_COLOR1 0x02u
#define MATERIAL_COLOR2 0x04u
#define MATERIAL_ALPHA 0x08u
#define MATERIAL_VALUE30 0x10u    /* also: textured groups use the alternate light / scratch layout */

typedef struct Material {
    u32 flags;                    /* 0x00: MATERIAL_* */
    ColorRgbF color0;             /* 0x04 */
    ColorRgbF color1;             /* 0x10 */
    ColorRgbF color2;             /* 0x1c */
    f32 color2_power;             /* 0x28 */
    f32 alpha;                    /* 0x2c: below MATERIAL_ALPHA_OPAQUE_MIN the group goes to the translucent list */
    f32 value30;                  /* 0x30 */
} Material; /* 0x34 bytes */

#define MATERIAL_ALPHA_OPAQUE_MIN 0.99803996f /* literal: alpha >= this is opaque */
#define MATERIAL_ALPHA_ZERO_MAX 0.00196f      /* literal: alpha <= this gives alpha byte 0 */

/* ---- Meshes ---- */

/* One vertex of a polygon: indices of its position and its normal. */
typedef struct MeshVertRef {
    u16 pos;
    u16 normal;
} MeshVertRef;

/* Called by MeshIter_ForEachPoly for each polygon: its vertices, their UVs (2 f32 per vertex; NULL when the
 * group has no MESH_GROUP_UV) and the vertex count (3, 4 or n). */
typedef void (*MeshPolyFn)(const MeshVertRef *verts, const f32 *uvs, s32 count);

/* Computes a vertex colour (g_meshLightFn, g_meshLightTexFn). */
typedef void (*MeshLightFn)(ColorRgbF *out, const Vec3 *pos, const Vec3 *normal);

/* MeshGroup.flags (also copied to g_meshGroupFlags). */
#define MESH_GROUP_UV 0x0001u          /* polygons carry UVs */
#define MESH_GROUP_COLOR_FN 0x0002u    /* g_meshColorFn comes from a lookup table */
#define MESH_GROUP_KEEP_LIST 0x0004u   /* the texture's alpha does not choose the list */
#define MESH_GROUP_ALT_LIGHT 0x0008u   /* use the alternate light functions */
#define MESH_GROUP_ADDITIVE 0x0010u    /* translucent groups blend additively (TSP DST = one) */
#define MESH_GROUP_ALT_VERTEX 0x0200u  /* use the alternate vertex functions (g_meshUseAltVertexFns) */
#define MESH_GROUP_FIELD_MASK 0xf000u  /* a 4-bit field copied into the polygon header */

/* A group of polygons sharing a material and texture. Its polygon data follows the header at 0x14:
 * tri_count triangles, quad_count quads, then poly_count polygons of any size. With MESH_GROUP_UV a triangle
 * is 0x24 bytes (3 MeshVertRef + 3 UV pairs), a quad 0x30; without it 0xc and 0x10. A polygon of any size is
 * a u16 count n, 2 bytes padding, n MeshVertRef and (with MESH_GROUP_UV) n UV pairs. */
typedef struct MeshGroup {
    Material *material;           /* 0x00 */
    struct SpriteTexture *texture;/* 0x04: NULL = untextured */
    u16 flags;                    /* 0x08: MESH_GROUP_* */
    u16 tri_count;                /* 0x0a */
    u16 quad_count;               /* 0x0c */
    u16 poly_count;               /* 0x0e */
    u32 param_10;                 /* 0x10: copied to g_meshGroupParam */
} MeshGroup; /* 0x14 bytes + polygon data */

/* Mesh data (a model-cache entry). Its groups start at (u8 *)mesh + group_offset. */
typedef struct Mesh {
    u8 unknown_00[0x2];
    u8 flags_02;                  /* 0x02: MESH_NORMALS_USED (s27.h) */
    u8 unknown_03;
    u32 shape_offset;             /* 0x04: byte offset of the main BodyShape (S29's BodyModel is this data) */
    u8 unknown_08[0x4];
    Vec3 offset;                  /* 0x0c: with MESH_NODE_POS_SET the centre is xform * -offset (MESH_OFFSET) */
    s32 count_18;                 /* 0x18: joints (s27.h's MeshJoint); posed as MESH_ITEM_18_SIZE items (s01.h) */
    u32 joints_offset;            /* 0x1c: byte offset of the MeshJoint array (MESH_JOINTS) */
    s32 position_count;           /* 0x20: probably the Vec3 count at positions_offset (not read) */
    u32 positions_offset;         /* 0x24: byte offset of the Vec3 positions, in joint order (MESH_POSITIONS) */
    s32 normal_count;             /* 0x28: probably the Vec3 count at normals_offset (not read) */
    u32 normals_offset;           /* 0x2c: byte offset of the Vec3 normals (MESH_NORMALS) */
    u32 total_polys;              /* 0x30: polygons in all groups */
    u32 group_offset;             /* 0x34 */
    s32 shape_count;              /* 0x38: extra BodyShapes (MESH_SHAPE_COUNT) */
    u32 shapes_offset;            /* 0x3c: their byte offset from the mesh */
    s32 point_count;              /* 0x40: model points, 0x30 bytes each (MESH_COUNT_40) */
    u32 point_refs_offset;        /* 0x44: MeshPointRef[point_count], then the joints' point positions */
} Mesh;

/* Walks the groups of a mesh (MeshIter_Init, MeshIter_ForEachPoly). */
typedef struct MeshIter {
    MeshGroup *group;             /* the next group */
    s32 polys_left;
} MeshIter;

/* A scene node with a mesh. RigidBody (s29.h) has this layout at its start. */
typedef struct MeshNode {
    Transform xform;              /* 0x00 */
    u32 flags;                    /* 0x30: MESH_NODE_* (s01.h, s25.h) */
    Mesh *mesh;                   /* 0x34: a g_modelCache entry */
    u8 *data_38;                  /* 0x38: its word 0x44 + 8 is the update argument (MESH_NODE_DATA_38) */
    const struct BodyShape *shapes; /* 0x3c: world-space copy of the mesh's shapes (MESH_NODE_SHAPES) */
    u8 *scratch;                  /* 0x40: lit vertex colours (MeshNode_LightVertices) */
    Transform *points;            /* 0x44: posed model points (MESH_NODE_POINTS, s16.h) */
    /* 0x48: the posed joints (s27.h's MESH_NODE_JOINTS); not a field because S03's MenuIconNode and MeshBody
     * embed a MeshNode and declare their own word at 0x48. So a node LOCAL that gets posed (MeshNode_PoseJoints,
     * MeshNode_Update with MESH_UPDATE_A, MeshNode_Draw) is never a bare MeshNode: declare a PosedMeshNode
     * (below, 0x4c bytes) and pass &posed.node, or MeshNode_PoseJoints writes past the local. */
} MeshNode; /* 0x48 bytes */

/* A MeshNode with its posed-joints word. A node local that goes to MeshNode_PoseJoints, to MeshNode_Update with
 * MESH_UPDATE_A or to MeshNode_Draw must be one of these: MeshNode_PoseJoints writes MESH_NODE_JOINTS at 0x48, and
 * the original's frames reserve 0x4c. Pass &posed.node. */
typedef struct PosedMeshNode {
    MeshNode node;                /* 0x00 */
    struct JointXform *joints;    /* 0x48: MESH_NODE_JOINTS (s27.h) */
} PosedMeshNode; /* 0x4c bytes */

/* g_meshColorFns entries: rewrite a vertex's UV pair (Mesh_InstallUvFns fills [1..3]). */
typedef void (*MeshUvFn)(f32 *out_uv, const f32 *uv);

/* The polygon functions of one draw mode (MeshNode_DrawGroups mode & 3). */
typedef struct MeshEmitSet {
    MeshPolyFn untextured;
    MeshPolyFn textured;          /* g_meshLightTexFn is the 0x8c075036 one */
    MeshPolyFn textured_alt;      /* the others */
} MeshEmitSet; /* 0xc bytes */

/* g_meshHeaders: polygon headers by list and texturing. */
#define MESH_HEADER_FLAT_OPAQUE 0
#define MESH_HEADER_FLAT_TRANSLUCENT 1
#define MESH_HEADER_TEX_OPAQUE 2
#define MESH_HEADER_TEX_PUNCHTHROUGH 3
#define MESH_HEADER_TEX_TRANSLUCENT 4

/* MeshNode_DrawGroups mode bits. */
#define MESH_DRAW_EMIT_SET_MASK 0x3u  /* index into g_meshEmitSets */
#define MESH_DRAW_LIT 0x1u            /* vertex colours are already in node->scratch (else S25 lights them) */
#define MESH_DRAW_NO_SHADOW 0x4u      /* clear PCW bit 7 (modifier-volume shadow) */
#define MESH_DRAW_CLEAR_COLOR2 0x8u   /* MATERIAL_COLOR2 is cleared while the groups are drawn */

#define PVR_PCW_SHADOW 0x80u          /* PCW bit 7 */
#define PVR_TSP_DST_ONE 0x04000000u

/* Runtime helpers 0x8c067c2c (bitfield store) and 0x8c081b58 (bitfield load) take their arguments in
 * r0-r2, not as C parameters: keep their tc_call calls as they are in the raw code. */

#endif
