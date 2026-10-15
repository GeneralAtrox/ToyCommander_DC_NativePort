#include "game.h"

/* Transforms the bounding sphere of a shape: the centre as a point by xf, the radius scaled. */
static void Shape_CopyBound(BodyShape *out, const BodyShape *in, const Transform *xf, f32 scale)
{
    Vec3_Transform(&out->center, xf, &in->center);
    out->radius = in->radius * scale;
}

/* Copies one collision shape record from *src to *dst and moves both cursors past it. The 4-byte header is copied
 * unchanged; points are transformed by xf, axes and hull normals by rot, and radii and box sizes multiplied by
 * scale. A shape of an unknown type is only its header. */
void Shape_CopyTransformed(u8 **dst, const u8 **src, const Transform *xf, const Mat3 *rot, f32 scale)
{
    const BodyShape *in = (const BodyShape *)*src;
    BodyShape *out = (BodyShape *)*dst;
    u8 type = in->type;
    u32 record_size = BODY_SHAPE_SIZE_OTHER;
    int i;

    out->type = in->type;
    out->flags = in->flags;
    out->unknown_02 = in->unknown_02;
    *dst = (u8 *)out + 4;
    *src = (const u8 *)in + 4;

    switch (type) {
    case BODY_SHAPE_SPHERE:
        Shape_CopyBound(out, in, xf, scale);
        record_size = BODY_SHAPE_SIZE_SPHERE;
        break;

    case BODY_SHAPE_BOX:
        Shape_CopyBound(out, in, xf, scale);
        Vec3_Transform(&out->box_center, xf, &in->box_center);
        Xmtrx_LoadMat3(rot);
        Xmtrx_TransformDir(&out->axes.row[0], &in->axes.row[0]);
        Xmtrx_TransformDir(&out->axes.row[1], &in->axes.row[1]);
        Xmtrx_TransformDir(&out->axes.row[2], &in->axes.row[2]);
        out->size.x = in->size.x * scale;
        out->size.y = in->size.y * scale;
        out->size.z = in->size.z * scale;
        record_size = BODY_SHAPE_SIZE_BOX;
        break;

    case BODY_SHAPE_CYLINDER: {
        ShapeBody *body_out = SHAPE_BODY(out);
        const ShapeBody *body_in = SHAPE_BODY(in);

        Shape_CopyBound(out, in, xf, scale);
        Xmtrx_LoadTransform(xf);
        Xmtrx_TransformPoint(&body_out->cylinder.end_a, &body_in->cylinder.end_a);
        Xmtrx_TransformPoint(&body_out->cylinder.end_b, &body_in->cylinder.end_b);
        body_out->cylinder.radius_a = body_in->cylinder.radius_a * scale;
        body_out->cylinder.radius_b = body_in->cylinder.radius_b * scale;
        record_size = BODY_SHAPE_SIZE_2;
        break;
    }

    case BODY_SHAPE_HULL: {
        ShapeBody *body_out = SHAPE_BODY(out);
        const ShapeBody *body_in = SHAPE_BODY(in);

        Shape_CopyBound(out, in, xf, scale);
        Xmtrx_LoadTransform(xf);
        for (i = 0; i < HULL_CORNERS; i++) {
            Xmtrx_TransformPoint(&body_out->hull.corners[i], &body_in->hull.corners[i]);
        }
        Xmtrx_LoadMat3(rot);
        for (i = 0; i < HULL_FACES; i++) {
            Xmtrx_TransformDir(&body_out->hull.normals[i], &body_in->hull.normals[i]);
        }
        record_size = BODY_SHAPE_SIZE_3;
        break;
    }

    default:
        break;
    }

    *dst = (u8 *)out + record_size;
    *src = (const u8 *)in + record_size;
}
