/* S27: the hand-written XMTRX library (matrix stack, loads, stores, products, rotations, scales, translations,
 * point transforms and screen projection), mesh joint posing and vertex projection, entity centres and shadows,
 * box corners of a body's bound, and the script ops that read a centre or start a spline track.
 * Vec3, Mat3, Transform: common.h. MeshNode, Mesh: s17.h. JointPose: s04.h. ScreenPoint: s15.h. Entity,
 * RigidBody, BodyShape, GameWorld (s29.h) come later in types.h: the macros below expand where used. */
#ifndef S27_H
#define S27_H

/* ---- XMTRX conventions ----
 * XMTRX is the back FPU bank (xf0..xf15); ftrv multiplies it by a column vector. The library keeps vectors in
 * reversed order: a point (x, y, z) is fv0 = (fr2, fr1, fr0) or fv12 = (fr14, fr13, fr12), with w in fr3 / fr15.
 * Xmtrx_LoadTransform(xf) makes XMTRX * v = xf->rot * v + xf->pos: rot.row[0] goes to fr10, fr6, fr2, row[1] to
 * fr9, fr5, fr1, row[2] to fr8, fr4, fr0, pos to fr14, fr13, fr12; fr11, fr7, fr3 = 0 and fr15 = 1. Xmtrx_Store*
 * read back the same places. The VecAcc_* accumulator (fr12..fr14, s25.h's VACC_X/Y/Z) survives every call here.
 * A loader fills the bank it swaps to and swaps back; Xmtrx_FinishLoad is their shared tail.
 *
 * Products: Xmtrx_Mul* set XMTRX = XMTRX * L (L applied first to a point), Xmtrx_PreMul* set XMTRX = L * XMTRX,
 * where L is what the named loader would put in XMTRX. Both run the loader through Xmtrx_MulLoaded /
 * Xmtrx_PreMulLoaded (the loader address in r0, its argument in r4, and fr12 as the stack word saved_fr12: every
 * caller pushes fr12 in its branch delay slot and the shared tail pops that word back into fr12, so the accumulator
 * comes through unchanged; pass sh4_fr(12)). Xmtrx_PreMulLoaded's loader returns into
 * Xmtrx_MulLoaded's ftrv tail (8c06163e, set as PR): keep that control flow as the raw code has it. Likewise
 * Xmtrx_PreMulPoppedInverse runs Xmtrx_SwapTop and then the body of Xmtrx_InvertMulPop2 (8c0616ee), and
 * Xmtrx_LoadRotYXZ runs Xmtrx_LoadRotY and then the tail of Xmtrx_RotateYXZ (8c061aa0): these are code
 * addresses, not globals. */
typedef void (*XmtrxLoadFn)(const void *arg);
/* Where a shared tail (Xmtrx_MulLoadedTail, Xmtrx_RotateMat3Tail) jumps: its caller's return address, in r2.
 * The caller pushed fr12, fr13, fr14 and then (other bank) fr15; the tail pops them back as its stack words. */
typedef void (*XmtrxReturnFn)(void);

/* ---- Matrix stack ----
 * Xmtrx_Push stores XMTRX below g_xmtrxStack (fmov with FPSCR.SZ = 1: 8-byte pairs) and moves it down one
 * entry; Xmtrx_Pop loads the top entry into XMTRX and moves up; Xmtrx_LoadTop loads it without popping.
 * g_xmtrxStack starts at its own address, the end of g_xmtrxStackArea. */
#define XMTRX_STACK_DEPTH 32

/* One saved XMTRX: pair[i] = xf(14 - 2i), xf(15 - 2i). */
typedef struct XmtrxSaved {
    f32 pair[8][2];
} XmtrxSaved; /* 0x40 bytes */

/* Element-wise forms (Xmtrx_PopAdd, Xmtrx_PopSub = XMTRX - popped, Xmtrx_PopRevSub = popped - XMTRX;
 * Xmtrx_AddTransform / Xmtrx_AddMat3 and Xmtrx_RevSubTransform / Xmtrx_RevSubMat3 = loaded - XMTRX). The
 * Transform/Mat3 forms load the matrix with pos in fr11, fr7, fr3 (the w row) and leave the bottom row and w at
 * 0, 0, 0, 1; their translation column takes fr11 after it was changed, and the Mat3 forms read fr11 without
 * loading it (hand-written quirks): keep the raw arithmetic. No game code calls these. */

/* Xmtrx_Invert: XMTRX = adjugate / determinant (S15's Xmtrx_Determinant and Xmtrx_Adjugate). */

/* Xmtrx_Scale goes through Xmtrx_MulLoaded, which passes r4 on to the loader: the original takes r4 as an
 * argument. pass_r4: pass what r4 holds at the call in the original (the previous call's first argument). */

/* ---- Point arrays ----
 * Xmtrx_TransformPoints (w = 1) and Xmtrx_TransformDirs (w = 0) transform count Vec3 from *src to *dst and move
 * both cursors past them. Xmtrx_ProjectPoints transforms count points and writes ScreenPoint records:
 * depth = the transformed z, x = (g_screenCenterX * z - g_screenScaleX * x) / z, y likewise with
 * g_screenCenterY / g_screenScaleY, w = 1 / z; when z <= g_nearZ, x and y stay undivided and w.bits is
 * SCREEN_POINT_BEHIND. Xmtrx_ProjectPointsKeepView also stores each transformed point at *view and returns 1
 * when every point was in front (or count is 0). Vec3_ProjectToScreen projects points already in view space
 * (no XMTRX). VecAcc_ProjectToScreen does one point from the accumulator: fr14 = x, fr13 = y, fr15 = w (the
 * bits 0xffffffff when behind); it returns 1 in the low word when in front, the high word (r1) is 0xffffffff. */
#define MESH_MAX_VERTICES 2000        /* g_meshPositions, g_meshScreenPoints, g_meshNormals entries */
#define MESH_POSITIONS_BYTES 24000    /* Mesh_AllocVertexBuffers sizes: MESH_MAX_VERTICES * 12, * 16, * 12 */
#define MESH_SCREEN_POINTS_BYTES 32000
#define MESH_NORMALS_BYTES 24000

/* ---- Mesh joints ----
 * A mesh's joints (Mesh.count_18 of them) are MeshJoint records; joint 0 is the root. MeshNode_PoseJoints
 * fills a JointXform per joint in g_scratchCur (MESH_NODE_JOINTS, advancing g_scratchCur): the root starts as
 * the node rotation (Xmtrx_LoadMat3), moved by -MESH_OFFSET when MESH_NODE_POS_SET, and divided by its scale
 * (the length of the transformed z axis); each later joint starts as its parent's transform, translated by
 * offset * parent scale. With poses, joint i then gets poses[1 + i]: Xmtrx_Translate(&pos), Xmtrx_RotateYXZ,
 * scale *= pose scale. */
typedef struct MeshJoint {
    u32 unknown_00;
    s32 parent;                      /* 0x04: joint index */
    Vec3 offset;                     /* 0x08: from the parent, in the parent's frame */
    s32 vertex_count;                /* 0x14: its vertices in MESH_POSITIONS (in joint order) */
    s32 normal_count;                /* 0x18: its normals in MESH_NORMALS */
    s32 shape_count;                 /* 0x1c: its shape records after the main shape (MESH_SHAPES_OFFSET) */
    s32 point_vertex_count;          /* 0x20: its point positions (after the MeshPointRef array) */
} MeshJoint; /* 0x24 bytes */

/* A posed joint (MESH_ITEM_18_SIZE). */
typedef struct JointXform {
    Transform xform;                 /* 0x00: rotation without the scale */
    f32 scale;                       /* 0x30 */
} JointXform; /* 0x34 bytes */

/* A model point (Mesh.point_count of them, at MESH_POINT_REFS): MeshNode_UpdateShapes poses point i as
 * joints[joint].xform.rot with position g_meshPositions[pos] (after the point positions were transformed). */
typedef struct MeshPointRef {
    u16 pos;
    u16 joint;
} MeshPointRef;

/* Mesh words S17 has not declared (offsets are bytes from the mesh). */
#define MESH_FLAGS_02(m) (((const u8 *)(m))[2])
#define MESH_NORMALS_USED 0x1u        /* MESH_FLAGS_02: MeshNode_DrawPrelit also transforms the normals */
#define MESH_OFFSET(m) (*(const Vec3 *)((const u8 *)(m) + 0x0c))  /* MESH_NODE_POS_SET: centre = xf * -offset */
#define MESH_JOINTS(m) ((const MeshJoint *)((const u8 *)(m) + *(const u32 *)((const u8 *)(m) + 0x1c)))
#define MESH_POSITIONS(m) ((const Vec3 *)((const u8 *)(m) + *(const u32 *)((const u8 *)(m) + 0x24)))
#define MESH_NORMALS(m) ((const Vec3 *)((const u8 *)(m) + *(const u32 *)((const u8 *)(m) + 0x2c)))
#define MESH_POINT_REFS(m) ((const MeshPointRef *)((const u8 *)(m) + *(const u32 *)((const u8 *)(m) + 0x44)))

/* MeshNode word S17 has not declared: the posed joints (MeshNode_PoseJoints). */
#define MESH_NODE_JOINTS(n) (*(JointXform **)((u8 *)(n) + 0x48))

/* MeshNode_UpdateShapes (MESH_UPDATE_B): node->shapes = g_scratchCur; the main shape (MESH_SHAPE_OFFSET) and
 * each joint's shape_count records are copied by Shape_CopyTransformed with the joint transform (rotation
 * scaled by the joint scale); each joint's point_vertex_count point positions go through
 * Xmtrx_TransformPoints into a cursor that starts at g_meshPositions (the global itself is not moved). When
 * the mesh has points, node->points = g_scratchCur gets one Transform per MeshPointRef. */

/* MeshNode_Project* / MeshNode_ToViewSpace: XMTRX = g_viewTransform, translated to the node position; when
 * the mesh has more than one joint, XMTRX is pushed and reloaded (Xmtrx_LoadTop) for each joint and popped at
 * the end. Per joint: Xmtrx_MulTransform(&joint xform), normals by Xmtrx_TransformDirs into g_meshNormals,
 * Xmtrx_Scale(scale), then the vertices into the position / screen buffers. Each uses local cursors that start
 * at the globals. ProjectFull fills positions (view space), screen points and normals; ProjectWithNormals
 * screen points and normals; Project screen points only; ToViewSpace positions and normals. */

/* ---- Body bound corners ----
 * MeshNode_GetBoundCorners writes 8 corners: corners 0..3 one face, 4..7 the opposite face (corner 4 + i is
 * corner i moved along the third edge). A box main shape gives its box; any other shape the cube around its
 * world bounding sphere. CornerVec3_* are this module's own copies of the Vec3 helpers (each returns out). */
#define BOUND_CORNER_COUNT 8

/* ---- Shadows ----
 * World_DrawShadows walks the world's shadow list (an entity list {head, unused, count} at GameWorld 0x228,
 * linked by ext word 0x134) and draws, for each entity without ENTITY_STATE_HALTED and with state bit 0x8
 * (s06.h's ENTITY_STATE_BLOCKING),
 * its shadow (Entity_DrawShadow): the ext's shadow mesh (World_GetMesh) on a stack MeshNode with the body
 * rotation (turned by poses[1] when the entity has joint poses) at the body centre, posed with g_shadowPoses
 * (poses[1] copied from the entity; poses[3].pos.y = -50 - the height Entity_ProbeDown finds) and drawn as a
 * modifier volume (MeshNode_TryDrawModVol). Nothing is drawn when the probe hits nothing (GRID_PROBE_FAR). */
#define WORLD_SHADOW_LIST(w) (*(struct Entity **)((u8 *)(w) + 0x228))
#define WORLD_SHADOW_COUNT(w) (*(s32 *)((u8 *)(w) + 0x230))   /* 0: the list is not drawn */
#define ENTITY_EXT_SHADOW_MESH(x) (*(s32 *)((u8 *)(x) + 0x130))  /* World_GetMesh id; <= 0 none */
#define ENTITY_EXT_SHADOW_NEXT(x) (*(struct Entity **)((u8 *)(x) + 0x134))
#define SHADOW_POSE_COUNT 3           /* JointPoses_Reset(SHADOW_POSE_COUNT, g_shadowPoses) */
#define SHADOW_DROP_BASE (-50.0f)     /* literal: poses[3].pos.y = SHADOW_DROP_BASE - height */
#define SHADOW_NODE_FLAGS 6           /* MESH_NODE_CULL | MESH_NODE_VISIBLE (s25.h) */

/* ---- Entity mesh update ----
 * Entity_UpdateMesh(e, parts): ENTITY_GRID_PHASE_BEFORE (1) poses the body's joints with Entity_GetJointPoses
 * in e->scratch_a and its shapes in e->scratch_shapes (g_scratchCur is pointed at each, and restored at the
 * end); ENTITY_GRID_PHASE_AFTER (2) relights it: Light_SetList(NULL), Lights_AddWorldLights, the lights in its
 * grid range (unless ENTITY_STATE_NO_GRID), MeshNode_UpdateLighting in e->scratch_mesh, then sets s23.h's
 * ENTITY_STATE_MESH_LIT. MeshNode_UpdateShapes is called with r5 still holding the poses (not compared). */

/* ---- Script ops ----
 * ScriptOp_GetCenterX/Y/Z: a coordinate of Entity_GetCenterX/Y/Z(Script_EvalInt(ctx)). Entity_GetCenter*:
 * id 0 gives 0, ENTITY_SELF the current entity; kinds below ENTITY_KIND_XFORM give 0, kinds below
 * ENTITY_KIND_STATIC read the body as a Transform (its pos), the others MeshNode_GetCenter.
 * ScriptOp_StartTrack*: Entity_StartSplineTrack(g_currentEntityId, Script_EvalInt(ctx), 0, flags) with flags
 * 0, TRACK_FLAG_2, 0x8, 0x10; they return 0. */
#define TRACK_START_FLAG_8 0x08u
#define TRACK_START_FLAG_10 0x10u

/* Entity_StartSplineTrack: the track flags become (old flags & TRACK_KEEP_SPEED) | (flags + TRACK_START_ADD)
 * (an add: 5 = TRACK_ENABLED | TRACK_SPLINE); Spline word 0x08 is cleared first unless TRACK_SPLINE was set,
 * label = 0, locator_id = TRACK_LOCATOR_NONE, pc = script + offset, target = the body if unset. The four
 * key Transforms at Spline + 0x54, 0x84 (both the body pose: rotation and centre for kinds >= 5, else the whole
 * Transform), 0xb4 and 0xe4 (the next two locators, Track_NextLocator; copies when the track ends) are set
 * before Spline_Rebuild. */
#define TRACK_START_ADD 5

#endif
