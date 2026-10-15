#include "game.h"

/* Widens the six extremes (lowest and highest x, y and z) to take in vertex v. */
static void include_vertex(const Vec3 *v, Vec3 *min_x, Vec3 *min_y, Vec3 *min_z,
                           Vec3 *max_x, Vec3 *max_y, Vec3 *max_z)
{
    if (min_x->x > v->x) {
        *min_x = *v;
    }
    if (v->x > max_x->x) {
        *max_x = *v;
    }
    if (min_y->y > v->y) {
        *min_y = *v;
    }
    if (v->y > max_y->y) {
        *max_y = *v;
    }
    if (min_z->z > v->z) {
        *min_z = *v;
    }
    if (v->z > max_z->z) {
        *max_z = *v;
    }
}

/* Bounding sphere of the eight vertices stored at +0x10 of the sphere: the centre goes to +0 (a Vec3)
 * and the radius to +0xc. The centre starts at the midpoint of the axis pair with the widest span, then
 * the sphere is grown to take in each vertex that lies outside it. */
void Shape_FitHullBound(HullBody *hull)
{
    u32 param_1 = (u32)(uintptr_t)hull;
    Vec3 *centre = (Vec3 *)(uintptr_t)param_1;
    f32 *radius = (f32 *)((u8 *)centre + 0xc);
    f32 big = g_floatMax;
    Vec3 min_x = {big, big, big};
    Vec3 min_y = {big, big, big};
    Vec3 min_z = {big, big, big};
    Vec3 max_x = {-big, -big, -big};
    Vec3 max_y = {-big, -big, -big};
    Vec3 max_z = {-big, -big, -big};
    Vec3 *far_a;
    Vec3 *far_b;
    f32 span_x;
    f32 span_y;
    f32 span_z;
    f32 best;
    f32 radius_sq;
    f32 d;
    f32 inv;
    f32 t;
    f32 h;
    f32 w;
    f32 ow;
    Vec3 q;
    u32 i;

    for (i = 0; i < 8u; i++) {
        const Vec3 *v = (const Vec3 *)((const u8 *)centre + 0x10u + 12u * i);

        include_vertex(v, &min_x, &min_y, &min_z, &max_x, &max_y, &max_z);
    }

    span_x = Vec3_DistanceSq(&max_x, &min_x);
    span_y = Vec3_DistanceSq(&max_y, &min_y);
    span_z = Vec3_DistanceSq(&max_z, &min_z);

    far_a = &max_x;
    far_b = &min_x;
    best = span_x;
    if (span_y > best) {
        far_a = &max_y;
        far_b = &min_y;
        best = span_y;
    }
    if (span_z > best) {
        far_a = &max_z;
        far_b = &min_z;
    }

    centre->x = (far_b->x + far_a->x) * 0.5f;
    centre->y = (far_b->y + far_a->y) * 0.5f;
    centre->z = (far_b->z + far_a->z) * 0.5f;

    radius_sq = Vec3_DistanceSq(far_a, centre);
    *radius = sh4_fsqrt_rm(radius_sq);

    for (i = 0; i < 8u; i++) {
        const Vec3 *v = (const Vec3 *)((const u8 *)centre + 0x10u + 12u * i);

        d = Vec3_DistanceSq(centre, v);
        if (d > radius_sq) {
            inv = sh4_fsrra(d);
            t = 1.0f / inv;
            h = (*radius + t) * 0.5f;
            *radius = h;
            radius_sq = h * h;

            w = inv * h;
            centre->x = centre->x * w;
            centre->y = centre->y * w;
            centre->z = centre->z * w;

            ow = 1.0f - w;
            q.x = v->x * ow;
            q.y = v->y * ow;
            q.z = v->z * ow;

            centre->x = centre->x + q.x;
            centre->y = centre->y + q.y;
            centre->z = centre->z + q.z;
        }
    }
}
