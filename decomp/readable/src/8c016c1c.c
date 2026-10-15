#include "game.h"

/* Places a mine at a point of the owner's body: the mine starts at the body position plus that point's offset,
 * and its orientation is built from the forward axis and the owner's acceleration direction (the up axis). */
s32 Projectile_PlaceMine(Entity *owner, Projectile *p)
{
    RigidBody *body = owner->body;
    Transform *point;
    Vec3 forward;
    u32 index;

    index = (u32)p->point;
    if (index >= (u32)body->model->point_count) {
        return 1;
    }

    point = body->points + index;
    if (point == NULL) {
        return 1;
    }

    p->xform.pos.x = body->xform.pos.x + point->pos.x;
    p->xform.pos.y = body->xform.pos.y + point->pos.y;
    p->xform.pos.z = body->xform.pos.z + point->pos.z;

    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    Mat3_FromForwardUp(&p->xform.rot, &forward, &owner->ext.base->accel_dir);
    Mat3_Transpose(&p->xform.rot, &p->xform.rot);

    return 1;
}
