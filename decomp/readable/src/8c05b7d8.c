#include "game.h"

/* Byte size of a BodyShape, by its type. Unknown types have the small size 4. */
s32 BodyShape_GetSize(const BodyShape *shape)
{
    switch (shape->type) {
    case BODY_SHAPE_BOX:
        return BODY_SHAPE_SIZE_BOX;
    case BODY_SHAPE_SPHERE:
        return BODY_SHAPE_SIZE_SPHERE;
    case 2:
        return BODY_SHAPE_SIZE_2;
    case 3:
        return BODY_SHAPE_SIZE_3;
    default:
        return BODY_SHAPE_SIZE_OTHER;
    }
}
