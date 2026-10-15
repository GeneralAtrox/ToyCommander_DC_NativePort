#include "game.h"

/* Bit i of the result is set when body point i of the unit's UnitDef (UNIT_DEF_HAS_BODY_POINTS) lies in another body. */
u32 Unit_GetBodyContacts(Entity *e)
{
    RigidBody *body = e->body;
    UnitDef *def = e->ext.unit->def;
    const s32 *bodyPoints;
    u32 contacts = 0;
    s32 i;

    if (def == NULL || (def->flags & 0x20u) == 0) {
        return 0;
    }

    bodyPoints = def->body_points;
    for (i = 0; i < 5; i++) {
        s32 pointIndex = bodyPoints[i];
        Transform *point;
        Vec3 world;
        s32 touching;

        if (pointIndex == -1) {
            continue;
        }
        if ((u32)pointIndex >= (u32)body->model->point_count) {
            continue;
        }
        point = body->points + pointIndex;
        if (point == NULL) {
            continue;
        }

        world.x = body->xform.pos.x + point->pos.x;
        world.y = body->xform.pos.y + point->pos.y;
        world.z = body->xform.pos.z + point->pos.z;

        touching = Grid_PointInOtherBody(e, &world);
        contacts += (u32)touching << i;
    }

    return contacts;
}
