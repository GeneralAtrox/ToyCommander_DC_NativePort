#include "tc_rt.h"

/* FPSCR.DN=1: a denormal operand of fcmp counts as a zero of the same sign. */
static f32 flush_den(f32 x)
{
    if (x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

/* Returns 1 when the mask bit (0x4 at +0x60) is set and none of the four
 * fcmp/gt range tests branches to 8c07ad9e (the "no match" path). */
static u32 cell_ok(u32 p2, u32 r6)
{
    f32 a;
    f32 b;

    if ((rd32(r6 + 0x60) & 4u) == 0) {
        return 0;
    }
    a = flush_den(rdf32(p2));
    b = flush_den(rdf32(r6 + 0x3c));
    if (b > a) {
        return 0;
    }
    a = flush_den(rdf32(p2 + 8));
    b = flush_den(rdf32(r6 + 0x44));
    if (a > b) {
        return 0;
    }
    a = flush_den(rdf32(p2 + 4));
    b = flush_den(rdf32(r6 + 0x40));
    if (b > a) {
        return 0;
    }
    a = flush_den(rdf32(p2 + 0xc));
    b = flush_den(rdf32(r6 + 0x48));
    if (a > b) {
        return 0;
    }
    return 1;
}

u32 fn_8c07ad3c(u32 param_1, u32 param_2)
{
    u32 r6;
    u32 r0;

    /* mov.l r13,@-r15 : the caller's r13 is saved in the stack frame */
    wr32(0x8cffdffc, sh4_r(13));

    if ((rd32(param_2 + 0x14) & 0x400u) != 0) {
        r0 = rd32(param_2 + 0x18) & 0xfffffffbu;
        wr32(param_2 + 0x18, r0);
        return 0;
    }

    r6 = rd32(param_1);
    if (r6 != 0 && r6 != param_1) {
        for (;;) {
            if (cell_ok(param_2, r6)) {
                r0 = rd32(param_2 + 0x18) & 0xfffffffbu;
                wr32(param_2 + 0x18, r0);
                return 0;
            }
            r6 = rd32(r6);
            if (r6 == 0 || r6 == param_1) {
                break;
            }
        }
    }

    r0 = rd32(param_2 + 0x18) | 4u;
    wr32(param_2 + 0x18, r0);
    return 1;
}
