#include "game.h"

/* Writes the transform of one model point of a body to out, moved by the body position. A negative point, or
 * one past the model's point count, gives the body's own transform instead. Returns 1 when a point was used. */
s32 RigidBody_GetPointTransform(Transform *out, const RigidBody *body, s32 point)
{
    u32 count;
    Transform *entry;
    f32 x;
    f32 y;
    f32 z;

    if (point < 0) {
        *out = body->xform;
        return 0;
    }

    count = (u32)body->model->point_count;
    entry = NULL;
    if ((u32)point < count) {
        entry = body->points + point;
    }

    if (entry == NULL) {
        *out = body->xform;
        return 0;
    }

    *out = *entry;

    x = out->pos.x + body->xform.pos.x;
    y = out->pos.y + body->xform.pos.y;
    z = out->pos.z + body->xform.pos.z;

    out->pos.z = z;
    out->pos.y = y;
    out->pos.x = x;
    return 1;
}
