#include "game.h"

/* Tests the first two wheels of a unit: each wheel's body point, moved by the body position, must be over the
 * ground (Grid_PointOnGround). Returns 0 as soon as one fails, 1 when all tested wheels are on the ground. */
s32 Unit_FirstTwoWheelsOnGround(Entity *e)
{
    RigidBody *body = e->body;
    const UnitDef *def = e->ext.unit->def;
    s32 wheel_count;
    s32 checked_count;
    s32 i;

    if (def == NULL) {
        return 0;
    }
    wheel_count = def->wheel_count;
    if (wheel_count == 0) {
        return 0;
    }
    checked_count = (wheel_count > 2) ? 2 : wheel_count;

    for (i = 0; i < checked_count; i++) {
        const UnitWheelDef *wheel = &def->wheels[i];
        const BodyModel *model = body->model;
        s32 body_point = wheel->body_point;
        Transform *point_xf;
        Vec3 point;

        if (body_point < 0) {
            return 0;
        }
        if ((u32)body_point >= (u32)model->point_count) {
            return 0;
        }
        point_xf = body->points + body_point;
        if (point_xf == NULL) {
            return 0;
        }

        point.x = body->xform.pos.x + point_xf->pos.x;
        point.y = body->xform.pos.y + point_xf->pos.y;
        point.z = body->xform.pos.z + point_xf->pos.z;

        if (Grid_PointOnGround(e, &point) == 0) {
            return 0;
        }
    }
    return 1;
}
