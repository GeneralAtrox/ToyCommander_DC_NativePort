#include "game.h"

/* FPSCR.DN=1: a denormal operand compares as a signed zero. */
static f32 canon_den(f32 x)
{
    if (x < 1.17549435e-38f && x > -1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

/* Returns 1 when the two float triples (x, y, z) at param_1 and param_2 are equal, else 0. */
u32 Lib_CompareVec3(void *vecA, void *vecB)
{
    u32 param_1 = (u32)(uintptr_t)vecA;
    u32 param_2 = (u32)(uintptr_t)vecB;
    f32 *a = (f32 *)(uintptr_t)param_1;
    f32 *b = (f32 *)(uintptr_t)param_2;

    if (!(canon_den(a[0]) == canon_den(b[0]))) {
        return 0;
    }
    if (!(canon_den(a[1]) == canon_den(b[1]))) {
        return 0;
    }
    if (!(canon_den(a[2]) == canon_den(b[2]))) {
        return 0;
    }
    return 1;
}
