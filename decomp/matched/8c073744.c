#include "tc_rt.h"

/* FPSCR.DN=1: a denormal operand of an FPU compare counts as a zero of the same sign. */
static f32 canon_den(f32 x)
{
    if (x < 1.17549435e-38f && x > -1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

u32 fn_8c073744(u32 param_1, u32 param_2)
{
    /* fmov.s loads: all six are performed before the first branch. */
    f32 fr6 = canon_den(rdf32(param_2 + 0));
    f32 fr5 = canon_den(rdf32(param_1 + 0));
    f32 fr8 = canon_den(rdf32(param_2 + 4));
    f32 fr7 = canon_den(rdf32(param_1 + 4));
    f32 fr9 = canon_den(rdf32(param_1 + 8));
    f32 fr4 = canon_den(rdf32(param_2 + 8));

    /* fcmp/eq fr6,fr5 ; bf -> return 0 */
    if (!(fr5 == fr6)) {
        return 0;
    }
    /* fcmp/eq fr8,fr7 ; bf -> return 0 */
    if (!(fr7 == fr8)) {
        return 0;
    }
    /* fcmp/eq fr4,fr9 ; bf -> return 0 */
    if (!(fr9 == fr4)) {
        return 0;
    }
    return 1;
}
