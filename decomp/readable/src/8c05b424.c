#include "game.h"

/* The shape after shape in a shape list. Each type has its own record size; a type with no known size returns
 * shape itself (the caller then sees the same record again). */
const BodyShape *Shape_Next(const BodyShape *shape)
{
    const u8 *bytes = (const u8 *)shape;

    switch (shape->type) {
    case BODY_SHAPE_BOX:
        return (const BodyShape *)(bytes + BODY_SHAPE_SIZE_BOX);
    case BODY_SHAPE_SPHERE:
        return (const BodyShape *)(bytes + BODY_SHAPE_SIZE_SPHERE);
    case 2:
        return (const BodyShape *)(bytes + BODY_SHAPE_SIZE_2);
    case 3:
        return (const BodyShape *)(bytes + BODY_SHAPE_SIZE_3);
    default:
        return shape;
    }
}
