#include "game.h"

/* Half the angle between the XY directions of the segments a->b and b->c. The sign follows the turn direction. */
f32 Spline_TurnAngle(const Vec3 *a, const Vec3 *b, const Vec3 *c)
{
    Vec3 incoming;
    Vec3 outgoing;
    f32 dot;
    f32 xy_term;
    f32 yx_term;
    f32 cross_z;
    f32 angle;

    outgoing.x = c->x - b->x;
    outgoing.y = c->y - b->y;
    outgoing.z = 0.0f;
    Vec3_NormalizeOrZero(&outgoing, &outgoing);

    incoming.x = b->x - a->x;
    incoming.y = b->y - a->y;
    incoming.z = 0.0f;
    Vec3_NormalizeOrZero(&incoming, &incoming);

    dot = Vec3_Dot(&outgoing, &incoming);

    xy_term = outgoing.x * incoming.y;
    yx_term = outgoing.y * incoming.x;
    cross_z = xy_term - yx_term;

    angle = Math_Acos(dot);
    angle = angle * 0.5f;
    if (0.0f > cross_z) {
        angle = -angle;
    }
    return angle;
}
