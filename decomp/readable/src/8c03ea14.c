#include "game.h"

/* Draws a box around the point that param_4's transform puts at param_5's offset, built from three axes
 * (Mat3_MulVec3 of the view transform's rows, scaled by param_5's scale), and returns the address of the
 * data at param_5 + 0x50. */
const BodyShape *Shape_DrawBoxB(const MeshNode *node, const BodyShape *shape, u32 color)
{
    u32 param_4 = (u32)(uintptr_t)node;
    s32 param_5 = (s32)(uintptr_t)shape;
    const Transform *xf = (const Transform *)(uintptr_t)param_4;
    const Vec3 *offset = (const Vec3 *)(uintptr_t)(param_5 + 0x14);
    Mat3 axes;
    Vec3 center;
    Vec3 base;
    Vec3 corners[8];
    Vec3 pos;

    Mat3_MulVec3((Vec3 *)&axes.row[0], (const Mat3 *)&g_viewTransform, (const Vec3 *)(uintptr_t)(u32)(param_5 + 0x20));
    Mat3_MulVec3((Vec3 *)&axes.row[1], (const Mat3 *)&g_viewTransform, (const Vec3 *)(uintptr_t)(u32)(param_5 + 0x2c));
    Mat3_MulVec3((Vec3 *)&axes.row[2], (const Mat3 *)&g_viewTransform, (const Vec3 *)(uintptr_t)(u32)(param_5 + 0x38));
    Mat3_ScaleRows(&axes, &axes, (const Vec3 *)(uintptr_t)(param_5 + 0x44));

    pos.x = xf->pos.x + offset->x;
    pos.y = xf->pos.y + offset->y;
    pos.z = xf->pos.z + offset->z;
    Vec3_Transform(&center, &g_viewTransform, &pos);

    center.x = center.x - axes.row[0].x;
    center.y = center.y - axes.row[0].y;
    center.z = center.z - axes.row[0].z;
    center.x = center.x - axes.row[1].x;
    center.y = center.y - axes.row[1].y;
    center.z = center.z - axes.row[1].z;
    center.x = center.x - axes.row[2].x;
    center.y = center.y - axes.row[2].y;
    center.z = center.z - axes.row[2].z;

    Mat3_Scale(&axes, &axes, 2.0f);

    base = center;
    corners[0] = base;
    corners[1].x = base.x + axes.row[0].x;
    corners[1].y = base.y + axes.row[0].y;
    corners[1].z = base.z + axes.row[0].z;
    corners[2].x = corners[1].x + axes.row[1].x;
    corners[2].y = corners[1].y + axes.row[1].y;
    corners[2].z = corners[1].z + axes.row[1].z;
    corners[3].x = corners[2].x - axes.row[0].x;
    corners[3].y = corners[2].y - axes.row[0].y;
    corners[3].z = corners[2].z - axes.row[0].z;
    corners[4].x = base.x + axes.row[2].x;
    corners[4].y = base.y + axes.row[2].y;
    corners[4].z = base.z + axes.row[2].z;
    corners[5].x = corners[4].x + axes.row[0].x;
    corners[5].y = corners[4].y + axes.row[0].y;
    corners[5].z = corners[4].z + axes.row[0].z;
    corners[6].x = corners[5].x + axes.row[1].x;
    corners[6].y = corners[5].y + axes.row[1].y;
    corners[6].z = corners[5].z + axes.row[1].z;
    corners[7].x = corners[6].x - axes.row[0].x;
    corners[7].y = corners[6].y - axes.row[0].y;
    corners[7].z = corners[6].z - axes.row[0].z;

    Draw_Box3DB(corners, color);

    return (const BodyShape *)(uintptr_t)(s32)(param_5 + 0x50);
}
