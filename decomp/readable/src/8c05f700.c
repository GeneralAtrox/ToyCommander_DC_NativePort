#include "game.h"

/* Tests two cylinder shapes placed in the world: their bounding spheres first, then the tapered capsules between
 * their end points. Returns 1 when the capsule contact depth is below zero, 0 otherwise. */
u32 Shape_OverlapCylinderCylinder(const ShapeRef *a, const ShapeRef *b)
{
    ShapeBody *bodyA = SHAPE_BODY(a->shape);
    ShapeBody *bodyB = SHAPE_BODY(b->shape);
    /* World-space points of each shape: first the bounding sphere centres, then the capsule end points
     * (the end points reuse the same two slots). */
    Vec3 worldA;
    Vec3 worldB;
    Vec3 endB0;
    Vec3 endB1;
    LibContact contact;

    CollVec_Add(&worldA, &bodyA->bound.center, &a->offset);
    CollVec_Add(&worldB, &bodyB->bound.center, &b->offset);
    if (Lib_SphereOverlap(&worldA.x, &worldB.x, bodyA->bound.radius, bodyB->bound.radius) == 0) {
        return 0;
    }

    CollVec_Add(&worldA, &bodyA->cylinder.end_a, &a->offset);
    CollVec_Add(&worldB, &bodyA->cylinder.end_b, &a->offset);
    CollVec_Add(&endB0, &bodyB->cylinder.end_a, &b->offset);
    CollVec_Add(&endB1, &bodyB->cylinder.end_b, &b->offset);

    Lib_TaperedCapsulesContact(&contact, &worldA.x, &worldB.x, &endB0.x, &endB1.x,
                               bodyA->cylinder.radius_a, bodyA->cylinder.radius_b,
                               bodyB->cylinder.radius_a, bodyB->cylinder.radius_b);
    return (0.0f > contact.depth) ? 1u : 0u;
}
