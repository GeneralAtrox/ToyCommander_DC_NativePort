#include "game.h"

/* Writes the 8 corners of a box shape, in world space, to corners. The box centre is moved by xf. Corner 0 is
 * that centre less half of each edge; the edges are the box axes in world space, scaled to the full box. */
void Shape_GetBoxCorners(Vec3 *corners, const Transform *xf, const BodyShape *box)
{
    Mat3 edges;
    Vec3 origin;
    const f32 *half_size = &box->size.x;
    s32 i;

    Vec3_Transform(&origin, xf, &box->box_center);
    for (i = 0; i < 3; i++) {
        Vec3 *edge = &edges.row[i];
        f32 half = half_size[i];

        Mat3_MulVec3(edge, &xf->rot, &box->axes.row[i]);
        edge->x *= half;
        edge->y *= half;
        edge->z *= half;
        origin.x -= edge->x;
        origin.y -= edge->y;
        origin.z -= edge->z;
    }

    Mat3_Scale(&edges, &edges, 2.0f);
    *corners = origin;
    Corners_FromEdges(corners, edges.row);
}
