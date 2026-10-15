#include "game.h"

/* Builds a closed loop of four corners from the edge vectors: each corner is the previous one moved along an
 * edge, and the last one steps back along the first edge. Then the extrusion of the last edge is added. */
void Corners_FromEdges(Vec3 *corners, const Vec3 *edges)
{
    Vec3 corner;

    corner.x = corners[0].x + edges[0].x;
    corner.y = corners[0].y + edges[0].y;
    corner.z = corners[0].z + edges[0].z;
    corners[1] = corner;

    corner.x = corners[1].x + edges[1].x;
    corner.y = corners[1].y + edges[1].y;
    corner.z = corners[1].z + edges[1].z;
    corners[2] = corner;

    corner.x = corners[2].x - edges[0].x;
    corner.y = corners[2].y - edges[0].y;
    corner.z = corners[2].z - edges[0].z;
    corners[3] = corner;

    Corners_ExtrudeAdd(corners, &edges[2]);
}
