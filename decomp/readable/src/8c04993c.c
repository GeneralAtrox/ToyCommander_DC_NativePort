#include "game.h"

/* Returns 1 when p lies in one of the zone's shapes. The shapes are relative to the zone origin. */
s32 Zone_ContainsPoint(const Vec3 *p, const Zone *zone)
{
    const BodyShape *shape = ZONE_SHAPES(zone);
    s32 count = zone->shape_count;
    s32 index;

    for (index = 0; index < count; index++) {
        if (Shape_ContainsPoint(p, &zone->origin, shape) != 0) {
            return 1;
        }
        shape = Shape_Next(shape);
    }
    return 0;
}
