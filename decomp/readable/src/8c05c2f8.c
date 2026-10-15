#include "game.h"

/* Debug-draws one shape record in color, chosen by its type. Returns the next shape record;
 * an unknown type is returned unchanged. */
const BodyShape *Shape_Draw(MeshNode *node, const BodyShape *shape, u32 color)
{
    switch (shape->type) {
    case BODY_SHAPE_BOX:
        return Shape_DrawBox(node, shape, color);
    case BODY_SHAPE_SPHERE:
        return (const BodyShape *)(uintptr_t)(s32)(uintptr_t)Shape_DrawSphere((MeshNode *)node, (const BodyShape *)(uintptr_t)((s32)(uintptr_t)shape), color);
    case BODY_SHAPE_CYLINDER:
        return Shape_DrawCylinder(node, shape, color);
    case BODY_SHAPE_HULL:
        return (const BodyShape *)(uintptr_t)(s32)(uintptr_t)Shape_DrawHull((MeshNode *)(uintptr_t)((s32)(uintptr_t)node), (const BodyShape *)(uintptr_t)((s32)(uintptr_t)shape), color);
    default:
        return shape;
    }
}
