#include "game.h"

/* Copies a contact found by one shape pair into the result (the point, normal and depth). */
static void copy_contact(Contact *dst, const LibContact *src)
{
    dst->point.x = src->point[0];
    dst->point.y = src->point[1];
    dst->point.z = src->point[2];
    dst->normal.x = src->normal[0];
    dst->normal.y = src->normal[1];
    dst->normal.z = src->normal[2];
    dst->depth = src->depth;
}

/* Tests every shape pair of the two lists and keeps the contact with the least depth in out. A list with count n
 * is its bounding record plus n shapes; a list with count 0 is its bounding record alone. Returns nonzero when some
 * pair touches. */
static u32 collect_contacts(Contact *out, ShapeRef *refA, s32 countA, ShapeRef *refB, s32 countB)
{
    u32 found = 0;
    u32 aType;
    u32 index;
    const BodyShape *firstB;
    LibContact candidate;
    s32 remainingA;
    s32 remainingB;

    if (countA != 0) {
        refA->shape = Shape_Next(refA->shape);
    } else {
        countA = 1;
    }
    if (countB != 0) {
        refB->shape = Shape_Next(refB->shape);
    } else {
        countB = 1;
    }
    firstB = refB->shape;
    out->depth = g_floatMax;

    for (remainingA = countA; remainingA > 0; remainingA--) {
        aType = (u32)refA->shape->type << 2;
        refB->shape = firstB;
        for (remainingB = countB; remainingB > 0; remainingB--) {
            index = aType | (u32)refB->shape->type;
            if (g_shapeContactFns[index](&candidate, refA, refB) != 0) {
                found = 1;
                if (out->depth > candidate.depth) {
                    copy_contact(out, &candidate);
                }
            }
            refB->shape = Shape_Next(refB->shape);
        }
        refA->shape = Shape_Next(refA->shape);
    }
    return found;
}

/* Finds the contact between the shapes of two rigid bodies: the shape pair with the least penetration depth goes
 * to out. Returns nonzero when the bodies touch. Each body's first shape is its bounding shape. */
u32 RigidBody_FindContact(Contact *out, const RigidBody *a, const RigidBody *b)
{
    ShapeRef refA;
    ShapeRef refB;
    LibContact probe;
    Vec3 centerA;
    Vec3 centerB;
    s32 countA;
    s32 countB;
    u8 typeA;
    u8 typeB;

    countA = a->model->shape_count;
    countB = b->model->shape_count;
    refA.shape = a->shapes;
    refA.offset = a->xform.pos;
    refB.shape = b->shapes;
    refB.offset = b->xform.pos;

    if (countA == 0 && countB == 0) {
        return collect_contacts(out, &refA, countA, &refB, countB);
    }

    CollVec_Add(&centerA, &a->shapes->center, &a->xform.pos);
    CollVec_Add(&centerB, &b->shapes->center, &b->xform.pos);
    if (Lib_SphereOverlap(&centerA.x, &centerB.x, a->shapes->radius, b->shapes->radius) == 0) {
        return 0;
    }

    typeA = a->shapes->type;
    typeB = b->shapes->type;

    if (typeA == BODY_SHAPE_SPHERE) {
        if (typeB != BODY_SHAPE_BOX) {
            return collect_contacts(out, &refA, countA, &refB, countB);
        }
        if (Shape_ContactSphereBox(&probe, &refA, &refB) != 0) {
            return collect_contacts(out, &refA, countA, &refB, countB);
        }
        return 0;
    }

    if (typeA != BODY_SHAPE_BOX) {
        return collect_contacts(out, &refA, countA, &refB, countB);
    }

    if (typeB == BODY_SHAPE_SPHERE) {
        if (Shape_ContactBoxSphere(&probe, &refA, &refB) != 0) {
            return collect_contacts(out, &refA, countA, &refB, countB);
        }
        return 0;
    }
    if (typeB != BODY_SHAPE_BOX) {
        return collect_contacts(out, &refA, countA, &refB, countB);
    }

    /* Two boxes: a separating axis between their oriented boxes rules out contact. */
    CollVec_Add(&centerA, &a->shapes->box_center, &a->xform.pos);
    CollVec_Add(&centerB, &b->shapes->box_center, &b->xform.pos);
    if (Lib_ObbSeparatingAxis(&a->shapes->axes.row[0].x, &a->shapes->size.x, &centerA.x,
                              &b->shapes->axes.row[0].x, &b->shapes->size.x, &centerB.x) != 0) {
        return 0;
    }
    return collect_contacts(out, &refA, countA, &refB, countB);
}
