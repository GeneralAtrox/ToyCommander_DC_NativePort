#include "game.h"

/* Draws the node's world-space collision shapes, using the shape count of its mesh. Nothing is drawn when the
 * node has no shapes or no mesh. */
void MeshNode_DrawShapeList(MeshNode *node, u32 color)
{
    const BodyShape *shapes;
    Mesh *mesh;
    s32 shape_count;

    shapes = node->shapes;
    if (!shapes) {
        return;
    }
    mesh = node->mesh;
    if (!mesh) {
        return;
    }
    shape_count = mesh->shape_count;
    MeshNode_DrawShapes(node, shapes, shape_count, color);
}
