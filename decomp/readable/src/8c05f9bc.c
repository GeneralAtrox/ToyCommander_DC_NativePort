#include "game.h"

/* Tests the bounding record of each body (the first record of its shape list). Returns 0 when they rule out an
 * overlap, 1 when the shape pairs still have to be tested. */
static u32 BoundingShapesMayOverlap(const RigidBody *a, const RigidBody *b)
{
    const BodyShape *shapeA = a->shapes;
    const BodyShape *shapeB = b->shapes;
    ShapeBody *bodyA = SHAPE_BODY(shapeA);
    ShapeBody *bodyB = SHAPE_BODY(shapeB);
    ShapeRef refA;
    ShapeRef refB;
    LibContact contact;
    Vec3 centerA;
    Vec3 centerB;

    CollVec_Add(&centerA, &bodyA->bound.center, &a->xform.pos);
    CollVec_Add(&centerB, &bodyB->bound.center, &b->xform.pos);
    if (Lib_SphereOverlap((const f32 *)&centerA, (const f32 *)&centerB,
                          bodyA->bound.radius, bodyB->bound.radius) == 0) {
        return 0;
    }

    refA.shape = shapeA;
    refA.offset = a->xform.pos;
    refB.shape = shapeB;
    refB.offset = b->xform.pos;

    if (shapeA->type == BODY_SHAPE_SPHERE) {
        if (shapeB->type != BODY_SHAPE_BOX) {
            return 1;
        }
        return Shape_ContactSphereBox(&contact, &refA, &refB) != 0;
    }
    if (shapeA->type != BODY_SHAPE_BOX) {
        return 1;
    }
    if (shapeB->type == BODY_SHAPE_SPHERE) {
        /* Shape_ContactBoxSphere reads the sphere radius from fr5 and zeros from fr4, fr6, fr7; its prototype
         * has no float parameters. */
        sh4_set_fr(4, 0.0f);
        sh4_set_fr(5, bodyB->bound.radius);
        sh4_set_fr(6, 0.0f);
        sh4_set_fr(7, 0.0f);
        return Shape_ContactBoxSphere(&contact, &refA, &refB) != 0;
    }
    if (shapeB->type != BODY_SHAPE_BOX) {
        return 1;
    }

    /* Two boxes: the separating axis test on their box centres. */
    CollVec_Add(&centerA, &bodyA->box.center, &a->xform.pos);
    CollVec_Add(&centerB, &bodyB->box.center, &b->xform.pos);
    return Lib_ObbSeparatingAxis((const f32 *)&bodyA->box.axes, (const f32 *)&bodyA->box.half_size,
                                 (const f32 *)&centerA, (const f32 *)&bodyB->box.axes,
                                 (const f32 *)&bodyB->box.half_size, (const f32 *)&centerB) == 0;
}

/* Whether two rigid bodies overlap: their bounding records first, then every pair of shape records. Returns 1
 * as soon as a pair touches, else 0. */
u32 RigidBody_Overlaps(const RigidBody *a, const RigidBody *b)
{
    ShapeRef refA;
    ShapeRef refB;
    const BodyShape *firstB;
    s32 aCount = a->model->shape_count;
    s32 bCount = b->model->shape_count;
    s32 aLeft;
    s32 bLeft;

    refA.shape = a->shapes;
    refA.offset = a->xform.pos;
    refB.shape = b->shapes;
    refB.offset = b->xform.pos;

    if ((aCount | bCount) != 0 && BoundingShapesMayOverlap(a, b) == 0) {
        return 0;
    }

    /* A list with count n is its bounding record and n more. With n = 0 the bounding record alone is visited. */
    if (aCount == 0) {
        aLeft = 1;
    } else {
        refA.shape = Shape_Next(refA.shape);
        aLeft = aCount;
    }
    if (bCount == 0) {
        bCount = 1;
    } else {
        refB.shape = Shape_Next(refB.shape);
    }
    firstB = refB.shape;

    while (aLeft > 0) {
        /* Pair table index: a->type * 4 + b->type. */
        u32 row = (u32)refA.shape->type << 2;

        refB.shape = firstB;
        bLeft = bCount;
        while (bLeft > 0) {
            ShapeOverlapFn overlaps = g_shapeOverlapFns[row | refB.shape->type];

            if (overlaps(&refA, &refB) != 0) {
                return 1;
            }
            refB.shape = Shape_Next(refB.shape);
            bLeft--;
        }
        refA.shape = Shape_Next(refA.shape);
        aLeft--;
    }
    return 0;
}
