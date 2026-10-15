#include "game.h"

/* Draws a cylinder shape: a ring at each end (scaled to that end's radius), joined by spokes. The rings lie
 * in the node's frame, around the cylinder axis, and are drawn through the view transform. */
const BodyShape *Shape_DrawCylinder(MeshNode *node, const BodyShape *shape, u32 color)
{
    const CylinderBody *cylinder = &SHAPE_BODY(shape)->cylinder;
    /* Holds the axis first, then each end point in node space (the same slot is reused). */
    Vec3 point;
    Vec3 ring[RING_POINT_COUNT];
    Vec3 ring_a[RING_POINT_COUNT];
    Vec3 ring_b[RING_POINT_COUNT];

    point.x = cylinder->end_b.x - cylinder->end_a.x;
    point.y = cylinder->end_b.y - cylinder->end_a.y;
    point.z = cylinder->end_b.z - cylinder->end_a.z;
    Draw_MakeAxisRing16(&node->xform.rot, ring, &point);

    Xmtrx_LoadTransform(&g_viewTransform);
    Xmtrx_Translate(&node->xform.pos);

    Xmtrx_TransformPoint(&point, &cylinder->end_a);
    Vec3_ScaleAddArray16(ring_a, &point, ring, cylinder->radius_a);
    Xmtrx_TransformPoint(&point, &cylinder->end_b);
    Vec3_ScaleAddArray16(ring_b, &point, ring, cylinder->radius_b);

    Draw_Ring16(ring_a, color);
    Draw_Ring16(ring_b, color);
    Draw_Spokes16(ring_a, ring_b, color);

    return (const BodyShape *)((const u8 *)shape + BODY_SHAPE_SIZE_2);
}
