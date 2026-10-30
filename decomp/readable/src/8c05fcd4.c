#include "game.h"

typedef u32 (*ShapeContactBodyFn)(LibContact *out, const ShapeRef *a, const ShapeRef *b, const RigidBody *body);

/* Copies a contact's point, normal and depth. The impulse data is not part of the copy. */
static void contact_copy(Contact *dst, const Contact *src)
{
    dst->point = src->point;
    dst->normal = src->normal;
    dst->depth = src->depth;
}

/* Tests the shape against each shape of the body and keeps the deepest contact. A list with more than one shape
 * starts after its bounding shape. Contacts close to the kept one in depth and normal are averaged into it.
 * Returns 1 when any contact was found. */
u32 Shape_ContactBody(Contact *out, const BodyShape *shape, const Vec3 *offset, const RigidBody *body)
{
    ShapeRef self;
    ShapeRef other;
    /* Zeroed: a test that finds no contact can leave it unwritten, and the original's slot then reads as zeros. */
    Contact candidate = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, { 0, 0, 0, 0 } };
    s32 shape_count;
    s32 remaining;
    u32 shape_bits;
    u32 found = 0;
    s32 merged_count = 0;
    f32 gap;
    f32 dot;
    u32 merged;

    self.shape = shape;
    self.offset = *offset;
    other.shape = body->shapes;
    other.offset = body->xform.pos;
    shape_count = body->model->shape_count;

    if (shape_count != 0) {
        other.shape = Shape_Next(other.shape);
        remaining = shape_count;
    } else {
        remaining = 1;
    }

    out->depth = g_floatMax;
    shape_bits = (u32)shape->type << 2;

    while (remaining > 0) {
        ShapeContactBodyFn test;
        u32 index;

        index = shape_bits | (u32)other.shape->type;
        test = (ShapeContactBodyFn)g_shapeContactFns[index];
        /* The body is passed along in the fourth argument register. */
        if (test((LibContact *)&candidate, &self, &other, body) != 0) {
            found = 1;
            gap = candidate.depth - out->depth;
            merged = 0;
            if (gap < CONTACT_MERGE_DEPTH && gap > -CONTACT_MERGE_DEPTH) {
                dot = Vec3_Dot(&candidate.normal, &out->normal);
                if (dot > Math_Cos(CONTACT_MERGE_ANGLE)) {
                    if (out->depth > candidate.depth) {
                        contact_copy(out, &candidate);
                    }
                    CollVec_AddTo(&out->point, &candidate.point);
                    merged_count += 1;
                    merged = 1;
                }
            }
            if (!merged && out->depth > candidate.depth) {
                merged_count = 1;
                contact_copy(out, &candidate);
            }
        }
        other.shape = Shape_Next(other.shape);
        remaining -= 1;
    }

    if (merged_count != 0) {
        f32 scale = 1.0f / (f32)merged_count;

        CollVec_Scale(&out->point, &out->point, scale);
    }
    return found;
}
