#include "game.h"

/* The model point that a wheel's ground test uses, or NULL when the wheel has none or the index is out of range. */
static Transform *Unit_WheelGroundPoint(RigidBody *body, const UnitWheelDef *wheel)
{
    u32 index;

    if (wheel->body_point == -1) {
        return NULL;
    }
    index = (u32)wheel->body_point;
    if (index >= (u32)body->model->point_count) {
        return NULL;
    }
    return &body->points[index];
}

/* Bit i is added for each wheel i whose ground point is inside another body (Grid_PointInOtherBody). */
u32 Unit_GetWheelContacts(Entity *e)
{
    UnitDef *def;
    RigidBody *body;
    const UnitWheelDef *wheel;
    Transform *point;
    Vec3 world;
    u32 contacts;
    s32 i;

    def = e->ext.unit->def;
    if (def == NULL) {
        return 0;
    }
    if (def->wheel_count == 0) {
        return 0;
    }

    body = e->body;
    contacts = 0;
    wheel = def->wheels;
    for (i = 0; i < def->wheel_count; i++) {
        point = Unit_WheelGroundPoint(body, wheel);
        if (point != NULL) {
            world.x = body->xform.pos.x + point->pos.x;
            world.y = body->xform.pos.y + point->pos.y;
            world.z = body->xform.pos.z + point->pos.z;
            contacts += ((u32)Grid_PointInOtherBody(e, &world)) << (i & 31);
        }
        wheel++;
    }
    return contacts;
}
