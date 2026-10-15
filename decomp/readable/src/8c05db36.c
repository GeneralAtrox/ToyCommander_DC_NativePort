#include "game.h"

/* Tests whether p lies inside a tapered cylinder. The cylinder's ends are given relative to origin; the
 * end points are moved to world space and passed with the two radii to the tapered-cylinder test. */
u32 Shape_CylinderContainsPoint(const Vec3 *p, const Vec3 *origin, const CylinderBody *cylinder)
{
    Vec3 end_a;
    Vec3 end_b;

    end_a.x = cylinder->end_a.x + origin->x;
    end_a.y = cylinder->end_a.y + origin->y;
    end_a.z = cylinder->end_a.z + origin->z;
    CollVec_Add(&end_b, &cylinder->end_b, origin);

    return Lib_TaperedCylinderContainsPoint(&p->x, &end_a.x, &end_b.x, cylinder->radius_a, cylinder->radius_b);
}
