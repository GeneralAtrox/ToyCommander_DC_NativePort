#include "game.h"

/* Tests the depth range [nearDepth, farDepth] of a node along the view axis against the near and far planes.
 * Returns 0 when wholly outside, MESH_NODE_VISIBLE when partly inside, and MESH_NODE_VISIBLE | MESH_NODE_UNCLIPPED
 * when wholly inside. */
static u32 FrustumDepthVisibility(f32 nearDepth, f32 farDepth)
{
    if (nearDepth > g_farZ)
    {
        return 0u;
    }
    if (g_nearZ > farDepth)
    {
        return 0u;
    }
    if (g_nearZ > nearDepth)
    {
        return MESH_NODE_VISIBLE;
    }
    if (farDepth > g_farZ)
    {
        return MESH_NODE_VISIBLE;
    }
    return MESH_NODE_VISIBLE | MESH_NODE_UNCLIPPED;
}

/* A box shape: its extent along the view axes and the frustum sides, from its own orientation. */
static u32 CullBox(const MeshNode *node, const BoxBody *box)
{
    Vec3 center;
    f32 depth;
    f32 extent;
    f32 nearDepth;
    f32 extentX;
    f32 extentY;
    f32 planeDot;
    f32 planeExtent;
    u32 visibility;
    u32 side;

    VecAcc_Load(&node->xform.pos);
    VecAcc_Add(&box->center);
    VecAcc_Store(&center);
    Xmtrx_LoadMat3(&box->axes);
    Xmtrx_PreScaleXyz(&box->half_size);

    depth = VecAcc_Dot(&g_viewTransform.rot.row[2]);
    depth = depth - g_frustumDists[0];
    VecAcc_Load(&g_viewTransform.rot.row[2]);
    VecAcc_TransformDir();
    extent = VecAcc_SumAbs();
    nearDepth = depth - extent;
    visibility = FrustumDepthVisibility(nearDepth, depth + extent);
    if (visibility == 0u)
    {
        return 0u;
    }

    for (side = 0u; side < FRUSTUM_SIDE_COUNT; side++)
    {
        VecAcc_Load(&g_frustumNormals[side]);
        planeDot = VecAcc_Dot(&center);
        VecAcc_TransformDir();
        planeExtent = VecAcc_SumAbs();
        if (planeDot - planeExtent > g_frustumDists[1 + side])
        {
            return 0u;
        }
    }

    if (visibility != (MESH_NODE_VISIBLE | MESH_NODE_UNCLIPPED))
    {
        return visibility;
    }

    /* Wholly inside: cull when it is too small on screen. */
    VecAcc_Load(&g_viewTransform.rot.row[0]);
    VecAcc_TransformDir();
    extentX = VecAcc_SumAbs();
    VecAcc_Load(&g_viewTransform.rot.row[1]);
    VecAcc_TransformDir();
    extentY = VecAcc_SumAbs();
    if (nearDepth * nearDepth * CULL_SMALL_RATIO > g_screenScaleX * g_screenScaleY * extentX * extentY)
    {
        return 0u;
    }
    return visibility;
}

/* A shape that is not a box: a bounding sphere. */
static u32 CullBound(const MeshNode *node, const ShapeBound *bound)
{
    f32 depth;
    f32 radius;
    f32 nearDepth;
    u32 visibility;
    u32 side;

    VecAcc_Load(&node->xform.pos);
    VecAcc_Add(&bound->center);
    depth = VecAcc_Dot(&g_viewTransform.rot.row[2]);
    depth = depth - g_frustumDists[0];
    radius = bound->radius;
    nearDepth = depth - radius;
    visibility = FrustumDepthVisibility(nearDepth, depth + radius);
    if (visibility == 0u)
    {
        return 0u;
    }

    for (side = 0u; side < FRUSTUM_SIDE_COUNT; side++)
    {
        if (VecAcc_Dot(&g_frustumNormals[side]) - radius > g_frustumDists[1 + side])
        {
            return 0u;
        }
    }

    if (visibility != (MESH_NODE_VISIBLE | MESH_NODE_UNCLIPPED))
    {
        return visibility;
    }

    /* Wholly inside: cull when it is too small on screen. */
    if (nearDepth * nearDepth * CULL_SMALL_RATIO > radius * radius * g_screenScaleX * g_screenScaleY)
    {
        return 0u;
    }
    return visibility;
}

/* Culls a mesh node against the view frustum. Stores the visibility bits (MESH_NODE_VIS_MASK) in node->flags and
 * returns them. Only a node with MESH_NODE_CULL is tested; a node without shapes is visible. */
u32 MeshNode_CullToFrustum(MeshNode *node)
{
    u32 visibility;

    if ((node->flags & MESH_NODE_CULL) == 0u)
    {
        visibility = 0u;
    }
    else if (node->shapes == NULL)
    {
        visibility = MESH_NODE_VISIBLE;
    }
    else if (node->shapes->type == BODY_SHAPE_BOX)
    {
        visibility = CullBox(node, &SHAPE_BODY(node->shapes)->box);
    }
    else
    {
        visibility = CullBound(node, &SHAPE_BODY(node->shapes)->bound);
    }

    node->flags = (node->flags & ~MESH_NODE_VIS_MASK) | visibility;
    return visibility;
}
