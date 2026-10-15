#include "game.h"

/* Writes the world position of model point 'point' of the body to out and returns 1. If the body has no such point,
 * writes the body's own position instead and returns 0. */
s32 RigidBody_GetPointPos(Vec3 *out, const RigidBody *body, s32 point)
{
    const Transform *pointXf = NULL;

    if (point >= 0) {
        if ((u32)point < (u32)body->model->point_count) {
            pointXf = body->points + point;
        }
    }
    if (pointXf == NULL) {
        *out = body->xform.pos;
        return 0;
    }

    *out = pointXf->pos;
    out->x = out->x + body->xform.pos.x;
    out->y = out->y + body->xform.pos.y;
    out->z = out->z + body->xform.pos.z;
    return 1;
}
