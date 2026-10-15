#include "game.h"

/* Sets a cylinder shape to the two end points and their radii, then fits its bounding sphere. */
void Shape_SetCylinder(ShapeCylinder *out, const Vec3 *end_a, const Vec3 *end_b, f32 radius_a, f32 radius_b)
{
    CylinderBody *body;

    out->type = BODY_SHAPE_CYLINDER;
    out->flags = 0;
    out->value_02 = 0;

    out->end_a.x = end_a->x;
    out->end_a.y = end_a->y;
    out->end_a.z = end_a->z;

    out->end_b.x = end_b->x;
    out->end_b.y = end_b->y;
    out->end_b.z = end_b->z;

    out->radius_a = radius_a;
    out->radius_b = radius_b;

    body = (CylinderBody *)&out->bound_center;
    Shape_FitCylinderBound(body);
}
