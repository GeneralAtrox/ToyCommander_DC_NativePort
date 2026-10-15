#include "game.h"

/* Fills in a sphere shape: sphere type, cleared flags and reserved field, then centre and radius. */
void Sphere_Set(CollSphere *out, const Vec3 *center, f32 radius)
{
    out->type = BODY_SHAPE_SPHERE;
    out->flags = 0;
    out->value_02 = 0;
    out->center = *center;
    out->radius = radius;
}
