#include "game.h"

/* Component-wise sum and difference of two vectors. */
static Vec3 vec3_add(Vec3 a, Vec3 b)
{
    Vec3 sum;

    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

static Vec3 vec3_sub(Vec3 a, Vec3 b)
{
    Vec3 diff;

    diff.x = a.x - b.x;
    diff.y = a.y - b.y;
    diff.z = a.z - b.z;
    return diff;
}

/* Draws a box shape of a mesh node. The centre and the axes go through the view transform, the axes are
 * scaled by the box size, and the eight corners are walked from the first one along the edges. Returns the
 * shape after this box. */
const BodyShape *Shape_DrawBox(MeshNode *node, const BodyShape *shape, u32 color)
{
    Vec3 centre;
    Vec3 centre_view;
    Mat3 axes;
    Vec3 corners[8];

    Xmtrx_LoadTransform(&g_viewTransform);
    Xmtrx_TransformDir(&axes.row[0], &shape->axes.row[0]);
    Xmtrx_TransformDir(&axes.row[1], &shape->axes.row[1]);
    Xmtrx_TransformDir(&axes.row[2], &shape->axes.row[2]);
    Mat3_ScaleRows(&axes, &axes, &shape->size);

    centre = vec3_add(node->xform.pos, shape->box_center);
    Xmtrx_TransformPoint(&centre_view, &centre);

    /* Corner 0 is the centre minus the three half-edges. */
    corners[0] = vec3_sub(vec3_sub(vec3_sub(centre_view, axes.row[0]), axes.row[1]), axes.row[2]);

    /* The rows become full edges; the other corners step from corner 0 along them. */
    Mat3_Scale(&axes, &axes, 2.0f);
    corners[1] = vec3_add(corners[0], axes.row[0]);
    corners[2] = vec3_add(corners[1], axes.row[1]);
    corners[3] = vec3_sub(corners[2], axes.row[0]);
    corners[4] = vec3_add(corners[0], axes.row[2]);
    corners[5] = vec3_add(corners[4], axes.row[0]);
    corners[6] = vec3_add(corners[5], axes.row[1]);
    corners[7] = vec3_sub(corners[6], axes.row[0]);

    Draw_Box3DB(corners, color);
    return shape + 1;
}
