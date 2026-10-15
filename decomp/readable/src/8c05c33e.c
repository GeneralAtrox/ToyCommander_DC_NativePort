#include "game.h"

/* Draws a shape list in color. A list with count n > 0 starts with a bounding record that is stepped over,
 * then n shapes are drawn; count 0 draws the first record alone. */
void MeshNode_DrawShapes(MeshNode *node, const BodyShape *shapes, s32 count, u32 color)
{
    const BodyShape *shape = shapes;
    u32 remaining = (u32)count;

    if (remaining == 0) {
        remaining = 1;
    } else {
        shape = Shape_Next(shapes);
    }

    do {
        shape = Shape_Draw(node, shape, color);
        remaining--;
    } while (remaining != 0);
}
