#include "game.h"

/* Shape overlap test for a box against a sphere: the work is done by Shape_OverlapSphereBox. The original passes the
 * two shape references in swapped order (b first). */
u32 Shape_OverlapBoxSphere(const ShapeRef *a, const ShapeRef *b)
{
    return Shape_OverlapSphereBox((void *)b, (void *)a);
}
