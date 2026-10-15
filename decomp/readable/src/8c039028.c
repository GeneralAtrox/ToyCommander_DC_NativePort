#include "game.h"

/* The shape's bounding radius scaled by the length of the transform's first row. */
f32 Shape_GetWorldSphere(const Transform *xf, Vec3 *center, const BodyShape *shape)
{
    f32 scale;

    Vec3_Transform(center, xf, &shape->center);
    scale = sh4_fsqrt_rm(Vec3_LengthSq(&xf->rot.row[0]));
    return shape->radius * scale;
}
