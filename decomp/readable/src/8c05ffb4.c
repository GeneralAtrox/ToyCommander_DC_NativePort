#include "game.h"

/* Fits the bounding sphere of a cylinder to its two ends. The centre moves from end_a toward end_b by a weight
 * that is 0 at end_a and 1 at end_b (the weight is found from the two radii); the radius is the tapered
 * capsule's radius at that point. Outside the ends the sphere is the end's own. */
void Shape_FitCylinderBound(CylinderBody *cylinder)
{
    Vec3 axis;
    f32 axis_len_sq;
    f32 radius_a_sq;
    f32 radius_b_sq;
    f32 ratio;
    f32 weight;
    f32 along;
    f32 radius_sq;

    axis.x = cylinder->end_b.x - cylinder->end_a.x;
    axis.y = cylinder->end_b.y - cylinder->end_a.y;
    axis.z = cylinder->end_b.z - cylinder->end_a.z;
    axis_len_sq = Vec3_LengthSq(&axis);

    radius_a_sq = cylinder->radius_a * cylinder->radius_a;
    radius_b_sq = cylinder->radius_b * cylinder->radius_b;
    ratio = (radius_b_sq - radius_a_sq) / axis_len_sq;
    weight = (ratio + 1.0f) * 0.5f;

    if (weight >= 1.0f) {
        cylinder->bound.center = cylinder->end_b;
        cylinder->bound.radius = cylinder->radius_b;
    } else if (weight > 0.0f) {
        cylinder->bound.center.x = cylinder->end_a.x + axis.x * weight;
        cylinder->bound.center.y = cylinder->end_a.y + axis.y * weight;
        cylinder->bound.center.z = cylinder->end_a.z + axis.z * weight;

        along = axis_len_sq * weight;
        radius_sq = weight * along + radius_a_sq;
        cylinder->bound.radius = sh4_fsqrt_rm(radius_sq);
    } else {
        cylinder->bound.center = cylinder->end_a;
        cylinder->bound.radius = cylinder->radius_a;
    }
}
