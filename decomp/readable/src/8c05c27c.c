#include "game.h"

/* Draws a hull shape as its 8 corners in the node's transform (the view matrix, moved to the node position).
 * Returns the shape record after this one. */
const BodyShape *Shape_DrawHull(MeshNode *node, const BodyShape *shape, u32 color)
{
    const HullBody *hull = &SHAPE_BODY(shape)->hull;
    Vec3 corners[HULL_CORNERS];
    s32 i;

    Xmtrx_LoadTransform(&g_viewTransform);
    Xmtrx_Translate(&node->xform.pos);
    for (i = 0; i < HULL_CORNERS; i++) {
        Xmtrx_TransformPoint(&corners[i], &hull->corners[i]);
    }
    Draw_Box3DB(corners, color);

    return (const BodyShape *)((const u8 *)shape + BODY_SHAPE_SIZE_3);
}
