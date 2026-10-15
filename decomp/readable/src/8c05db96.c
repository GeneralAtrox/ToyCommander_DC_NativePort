#include "game.h"

/* Tests whether point p lies inside a hull placed at origin: the hull's corners are moved to origin, then the
 * box test against the hull's face normals gives the answer. */
u32 Shape_HullContainsPoint(const Vec3 *p, const Vec3 *origin, const HullBody *hull)
{
    Vec3 corners[HULL_CORNERS];

    Hull_OffsetCorners(corners, hull->corners, origin);
    return Lib_BoxContainsPoint((const f32 *)p, (const f32 *)corners, (const f32 *)hull->normals);
}
