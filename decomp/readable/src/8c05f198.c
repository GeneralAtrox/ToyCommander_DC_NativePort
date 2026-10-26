#include "game.h"

/* Shape overlap test for a box against a sphere: the work is done by fn_8c05f40c. The original passes the
 * two shape references in swapped order (b first). */
u32 Shape_OverlapBoxSphere(const ShapeRef *a, const ShapeRef *b)
{
    return fn_8c05f40c((u32)(uintptr_t)b, (u32)(uintptr_t)a);
}
