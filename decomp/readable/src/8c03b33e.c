#include "game.h"

/* Returns 1 when the ground test point of every wheel of the unit is on the ground, 0 as soon as one is not
 * (or a wheel has no body point). */
s32 Unit_AllWheelsOnGround(Entity *e)
{
    RigidBody *body = e->body;
    UnitDef *def = e->ext.unit->def;
    const UnitWheelDef *wheel;
    s32 count;

    if (def == NULL) {
        return 0;
    }
    count = def->wheel_count;
    if (count == 0) {
        return 0;
    }
    wheel = def->wheels;

    while (count > 0) {
        BodyModel *model;
        u32 point_index;
        Transform *point;
        Vec3 ground_point;

        if (wheel->body_point == -1) {
            return 0;
        }
        model = body->model;
        point_index = (u32)wheel->body_point;
        if (point_index >= (u32)model->point_count) {
            return 0;
        }
        point = &body->points[point_index];
        if (point == NULL) {
            return 0;
        }

        /* The model point is relative to the body position. */
        ground_point.x = body->xform.pos.x + point->pos.x;
        ground_point.y = body->xform.pos.y + point->pos.y;
        ground_point.z = body->xform.pos.z + point->pos.z;

        if (Grid_PointOnGround(e, &ground_point) == 0) {
            return 0;
        }
        wheel++;
        count--;
    }
    return 1;
}
