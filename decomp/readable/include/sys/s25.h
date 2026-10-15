/* S25: the hand-written vector accumulator and XMTRX helpers, the view frustum (camera planes, mesh node culling,
 * visible grid cells), occluders, the spatial grid's cell maths and node bounds (tabtree.c), entity tracks (paths
 * of locators in script bytecode), vertex lighting and light animation, and debug drawing of collision shapes.
 * Vec3, Mat3 and Transform are in common.h; Entity, RigidBody, BodyShape and GameWorld in s29.h; GridRange, Aabb,
 * GridQuery, GridCell and CollSphere in s28.h; GridNode, Light and ScriptCtx in s19.h; MeshNode in s17.h. */
#ifndef S25_H
#define S25_H

struct SplineTrack;  /* s11.h (comes later): a TrackState followed by a Spline */

/* ---- Vector accumulator ----
 * VecAcc_* functions keep one Vec3 in the FPU registers fr12..fr14 between calls (x in fr14, y in fr13, z in
 * fr12). Read and write it with sh4_fr(VACC_X) / sh4_set_fr(VACC_X, v), never through memory. A function that
 * only calls VecAcc_* functions passes the accumulator along: it neither saves nor restores it. */
#define VACC_X 14
#define VACC_Y 13
#define VACC_Z 12

/* VecAcc_NormalizeOrZero / VecAcc_NormalizeOrZAxis: below this squared length the vector counts as zero
 * (a literal, 0.0f). */
#define VACC_NORMALIZE_MIN 0.0f

/* ---- XMTRX ----
 * Xmtrx_LoadMat3 puts a Mat3 (rows) into XMTRX with no translation, so that XMTRX * v = m * v.
 * Xmtrx_TransformPoint uses w = 1, Xmtrx_TransformDir and VecAcc_TransformDir w = 0. */

/* ---- View frustum ----
 * Camera_UpdateFrustum fills g_frustumNormals (world-space outward normals of the left, right, top and bottom
 * planes, through the camera position) and g_frustumDists: [0] = dot(camera pos, view forward), where view
 * forward is g_viewTransform.rot.row[2]; [1 + i] = dot(camera pos, g_frustumNormals[i]). A point p is in front of
 * the camera by dot(p, forward) - g_frustumDists[0], and outside plane i when
 * dot(p, g_frustumNormals[i]) > g_frustumDists[1 + i]. */
#define FRUSTUM_SIDE_COUNT 4

/* MeshNode flags (MESH_NODE_FLAGS, s01.h) set by MeshNode_CullToFrustum. */
#define MESH_NODE_CULL 0x2u          /* the node is tested against the frustum */
#define MESH_NODE_VISIBLE 0x4u       /* some part may be on screen */
#define MESH_NODE_UNCLIPPED 0x8u     /* wholly inside the frustum: drawn without clipping */
#define MESH_NODE_VIS_MASK 0xcu      /* MESH_NODE_VISIBLE | MESH_NODE_UNCLIPPED, rewritten by each test */

/* MeshNode_CullToFrustum also culls a node whose screen size is too small: when
 * dist * dist * CULL_SMALL_RATIO > extent_x * extent_y * g_screenScaleX * g_screenScaleY (a literal). */
#define CULL_SMALL_RATIO 5.0f

/* MeshNode words S17 has not declared yet: the transform at the start, and the world-space copy of the
 * collision shapes (NULL when none; their positions are relative to the node position). */
#define MESH_NODE_XF(n) ((Transform *)(n))
#define MESH_NODE_SHAPES(n) (*(BodyShape **)((u8 *)(n) + 0x3c))

/* ---- Spatial grid (tabtree.c) ----
 * SpatialGrid words: S28 declares 0x30 as cell_size, but the code multiplies by it (cells per unit, the inverse
 * of the cell size); the cell size itself is at 0x24. A cell's second list (GridCell word 0x04) links the
 * occluders in the cell. */
#define GRID_CELL_SIZE(g) (*(Vec3 *)((u8 *)(g) + 0x24))
#define GRID_CELL_OCCLUDERS(c) (*(GridLink **)((u8 *)(c) + 0x04))
#define GRID_LINK_OCCLUDER 8         /* GridLink.type: GridLink.entity is an (Occluder *) */

/* GRID_NODE_TYPE (s01.h) values: what GRID_NODE_OWNER points to (GridNode_GetCellRange). */
#define GRID_NODE_ENTITY 1           /* an Entity: bounds of its body (kind >= GRID_ENTITY_KIND_MIN) */
#define GRID_NODE_LIGHT 2            /* an Entity whose body is a Light: a cube of the light's range */
#define GRID_NODE_ENTITY_3 3         /* as GRID_NODE_ENTITY */
#define GRID_NODE_MESH 5             /* a MeshNode */
/* 6 is WORLD_OBJECT_GRID_TYPE (s01.h): a WorldObject (its MeshNode is WORLD_OBJECT_NODE) */
#define GRID_NODE_SHAPE 7            /* a struct whose word 0x60 points to a GridShapeRef */
#define GRID_ENTITY_KIND_MIN 5       /* GRID_NODE_ENTITY: entities of a lower kind are not in the grid */

/* Owner word 0x60 of a GRID_NODE_SHAPE node. */
typedef struct GridShapeRef {
    u8 unknown_00[0xc];
    Vec3 pos;                        /* 0x0c */
    u8 unknown_18[0x34];
    BodyShape shape;                 /* 0x4c: the shape itself (only its start is declared) */
} GridShapeRef;

/* MeshNode_ComputeBoundingBox fails an assertion (S02's Debug_Fatalf(file, line, fmt)) when the node has a
 * model but no shapes: file ".\\tabtree.c" (0x8c09ff48), line 0xa4, message 0x8c09ff54. */
#define TABTREE_ASSERT_FILE 0x8c09ff48u
#define TABTREE_ASSERT_MSG 0x8c09ff54u
#define TABTREE_ASSERT_LINE 0xa4

/* ---- Collision shapes ----
 * A model's shapes are records of different sizes, one after another. Each starts with a type byte and a
 * bounding sphere; S29's BodyShape declares the common start, CollSphere (s28.h) is the sphere record. */
#define BODY_SHAPE_CYLINDER 2        /* BODY_SHAPE_BOX 0 and BODY_SHAPE_SPHERE 1 are in s29.h */
#define BODY_SHAPE_HULL 3

typedef struct ShapeBox {
    u8 type;                         /* 0x00: BODY_SHAPE_BOX */
    u8 flags;                        /* 0x01 */
    u16 value_02;                    /* 0x02 */
    Vec3 bound_center;               /* 0x04 */
    f32 bound_radius;                /* 0x10 */
    Vec3 center;                     /* 0x14 */
    Mat3 axes;                       /* 0x20 */
    Vec3 size;                       /* 0x44: scales the rows of axes (S29's BodyShape.size) */
} ShapeBox; /* 0x50 bytes */

/* Two end points with a radius at each (a cylinder or truncated cone). */
typedef struct ShapeCylinder {
    u8 type;                         /* 0x00: BODY_SHAPE_CYLINDER */
    u8 flags;
    u16 value_02;
    Vec3 bound_center;               /* 0x04 */
    f32 bound_radius;                /* 0x10 */
    Vec3 end_a;                      /* 0x14 */
    Vec3 end_b;                      /* 0x20 */
    f32 radius_a;                    /* 0x2c */
    f32 radius_b;                    /* 0x30 */
} ShapeCylinder; /* 0x34 bytes */

/* A convex hexahedron: eight corners and six face normals. */
typedef struct ShapeHull {
    u8 type;                         /* 0x00: BODY_SHAPE_HULL */
    u8 flags;
    u16 value_02;
    Vec3 bound_center;               /* 0x04 */
    f32 bound_radius;                /* 0x10 */
    Vec3 corners[8];                 /* 0x14 */
    Vec3 normals[6];                 /* 0x74 */
} ShapeHull; /* 0xbc bytes */

/* Shape_CopyTransformed copies the 4-byte header, transforms the bounding sphere centre (and the box centre,
 * cylinder ends and hull corners) by xf as points, the box axes and hull normals by rot as directions, and
 * multiplies radii and box sizes by scale. Then both cursors move past the record. */

/* Shape_Draw*: debug drawing of one shape record in color; each returns the next record. Spheres and hulls are
 * drawn by S27's Shape_DrawSphere and Shape_DrawHull. */
#define SHAPE_RING_POINTS 16         /* Mat3_RingPoints16: points 0x1000 angle units apart */

/* ---- Occluders ----
 * A box (8 corners, 6 quad faces) that hides what is behind it. Each frame Occluders_CollectVisible picks the
 * occluders in the frustum (from the camera's grid cell, or all of them when the camera is outside the grid)
 * and prepares them: Occluder_Update marks the faces toward the camera and Occluder_BuildSilhouette finds
 * the edges between a visible and a hidden face (an edge used once in the visible faces), with the plane through
 * the camera and each such edge. Occluder_HidesBox: every corner is behind every visible face and inside
 * every silhouette plane. */
#define OCCLUDER_MAX_CORNERS 8
#define OCCLUDER_MAX_FACES 6
#define OCCLUDER_MAX_EDGES 6
#define OCCLUDER_ACTIVE_MAX 20       /* g_activeOccluders: room up to S23's g_activeViewCams (not checked) */

typedef struct Occluder {
    s32 corner_count;                /* 0x000 */
    Vec3 corners[OCCLUDER_MAX_CORNERS]; /* 0x004 */
    s32 face_count;                  /* 0x064 */
    s32 faces[OCCLUDER_MAX_FACES][4]; /* 0x068: corner indices of each quad, in winding order */
    u32 face_visible[OCCLUDER_MAX_FACES]; /* 0x0c8: nonzero = the face is toward the camera */
    s32 edge_count;                  /* 0x0e0: silhouette edges */
    Vec3 edge_normals[OCCLUDER_MAX_EDGES]; /* 0x0e4: unit normals of the silhouette planes, outward */
    Vec3 face_normals[OCCLUDER_MAX_FACES]; /* 0x12c */
} Occluder; /* 0x174 bytes */

/* Occluder_BuildSilhouette scales (corner_a + corner_b - 2 * camera) by 0.5 and the edge normal by 250.0 into
 * locals it never reads again (left-over debug code): keep the computation, it is harmless. */

/* The world's occluders (GameWorld words S29 has not declared): an array of WORLD_OCCLUDER_COUNT. */
#define WORLD_OCCLUDERS(w) (*(Occluder **)((u8 *)(w) + 0xc4))
#define WORLD_OCCLUDER_COUNT(w) (*(s32 *)(*(u8 **)((u8 *)(w) + 0xc0) + 0x58))

/* ---- Entity tracks ----
 * A track is a script (World_GetScript(path_id)) of 16-bit opcodes at 2-byte aligned addresses, each followed
 * by its operand (Script_ReadIntConst / Script_ReadFloatConst). An entity follows its track (Entity + 0x254)
 * from locator to locator; in TRACK_SPLINE mode the locators are the keys of the track's Spline. */
#define TRACK_OP_END 0x107           /* stop: the pc stays on this opcode, TRACK_DONE is set */
#define TRACK_OP_LABEL 0x108         /* int: a label (Track_FindLabel); saved in TrackState.label */
#define TRACK_OP_LOCATOR 0x109       /* int: a locator id (World_GetLocator) to move to */
#define TRACK_OP_JUMP 0x10a          /* int: byte offset from the script start */
#define TRACK_OP_SPEED 0x10b         /* float: the throttle (units) or the speed fraction (TRACK_SPLINE) */

/* Constant operands (Script_ReadIntConst, Script_ReadFloatConst). Any other opcode reads as 0. */
#define SCRIPT_OP_CONST_ZERO 0xa3    /* float 0.0 */
#define SCRIPT_OP_CONST_MINUS_ONE 0xa6 /* float -1.0 */
#define SCRIPT_OP_CONST_F32 0xb6     /* a 4-byte aligned f32 follows */
#define SCRIPT_OP_CONST_S8 0xc2      /* an s8 follows */
#define SCRIPT_OP_CONST_S16 0xc3     /* a 2-byte aligned s16 follows */
#define SCRIPT_OP_CONST_S32 0xc4     /* a 4-byte aligned s32 follows */

/* TrackState.flags */
#define TRACK_ENABLED 0x01u          /* Entity_JumpToTrackLabel does nothing without it */
#define TRACK_FLAG_2 0x02u           /* passed on to Unit_SteerToward (S04) and Entity_StartSplineTrack (S27) */
#define TRACK_SPLINE 0x04u           /* the entity moves along the track's Spline */
#define TRACK_DONE 0x20u             /* TRACK_OP_END reached; cleared by Entity_StartTrack */
#define TRACK_KEEP_SPEED 0x40u       /* S04's Entity_UpdateTrack leaves the Spline speed alone */

#define TRACK_LOCATOR_NONE (-1)
#define TRACK_ARRIVE_DOT 0.0001f     /* literal: the locator is passed when dot(dir, to target) drops below it */

/* The start of an entity's track (SplineTrack, s11.h, is a TrackState followed by a Spline at 0x24). Spline word
 * 0x00 is the maximum speed and word 0x04 the f32 speed (S04's Entity_UpdateTrack writes throttle * max speed
 * there; Entity + 0x27c); S11 owns Spline and has been asked to declare them. */
typedef struct TrackState {
    s32 path_id;                     /* 0x00: script id of the track */
    u32 flags;                       /* 0x04: TRACK_* */
    const u8 *pc;                    /* 0x08: the next opcode */
    s32 label;                       /* 0x0c: the last TRACK_OP_LABEL passed */
    s32 locator_id;                  /* 0x10: the locator being approached, TRACK_LOCATOR_NONE */
    Vec3 dir;                        /* 0x14: unit vector from the last position to the locator */
    Transform *target;               /* 0x20: the current locator, or the entity transform at the start */
} TrackState; /* 0x24 bytes */

/* The track of entity e (an Entity *): Entity word 0x254, which S29 has not declared yet. */
#define ENTITY_TRACK(e) ((struct SplineTrack *)((u8 *)(e) + 0x254))

/* UnitExt words S06 has not declared: the throttle a track sets (TRACK_OP_SPEED) and the ramp ticks passed with
 * it to S14's Ramp_SetTarget(&unit->throttle, ticks, value). Kinds 10 and 12 clamp the value to -1..1, kind 11 to
 * 0..1. */
#define UNIT_TRACK_THROTTLE(u) (*(f32 *)((u8 *)(u) + 0x168))
#define UNIT_TRACK_RAMP_TICKS(u) (*(s32 *)((u8 *)(u) + 0x16c))

/* ---- Lights ----
 * The lights on g_lightList are S19's Light (S15's Emitter starts with one: Emitter.light; its animation fields
 * follow from 0x74). Lights_ToViewSpace stores each lit light's position and direction (the third column of its
 * rotation) in view space; Lights_ShadeVertex sums the lights at a view-space vertex: out[0] diffuse,
 * out[1] specular (when g_curMaterial has MATERIAL_COLOR2; color2_power is the shininess). */
#define LIGHT_DIRECTIONAL 0x1u       /* Light.flags: only the direction matters */
#define LIGHT_SPOT 0x8u              /* Light.flags: cone_inner_sq .. cone_outer_sq apply */
#define LIGHT_MIN_INTENSITY 0.001f   /* literal: weaker contributions are skipped */

/* Light words; s19.h now declares them as Light.color, view_pos, view_dir and next (use the fields in new code). */
#define LIGHT_COLOR(l) (*(ColorRgbF *)((u8 *)(l) + 0x34))  /* the current colour (animated) */
#define LIGHT_VIEW_POS(l) (*(Vec3 *)((u8 *)(l) + 0x58))    /* Lights_ToViewSpace */
#define LIGHT_VIEW_DIR(l) (*(Vec3 *)((u8 *)(l) + 0x64))    /* Lights_ToViewSpace */
#define LIGHT_NEXT(l) (*(Light **)((u8 *)(l) + 0x70))      /* next on g_lightList */

/* Lights_UpdateAnimations, with the light as an (Emitter *) (s15.h): after a delay of a.value ticks the colour
 * goes from pos.value to dir.value in b.value ticks, holds for c.value ticks, then goes to start_pos in d.value
 * ticks (EMITTER_MODE_2: restarts after the hold instead). time_left counts the runs (EMITTER_FOREVER: no limit);
 * each restart calls Emitter_Start and moves start_time on. EMITTER_MODE_4 skips the delay and fade-in. */

#endif
