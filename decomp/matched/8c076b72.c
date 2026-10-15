#include "tc_rt.h"

/* fcmp/eq against 0.0 with FPSCR.DN=1: a denormal operand counts as a zero.
 * Looks at the bits only (exponent field zero means zero or denormal). */
static u32 fcmp_eq_zero(f32 x)
{
    union {
        f32 f;
        u32 u;
    } bits;
    bits.f = x;
    return ((bits.u & 0x7f800000u) == 0u) ? 1u : 0u;
}

void fn_8c076b72(u32 param_2, s32 param_3)
{
    u32 b = (u32)param_3;     /* r12 */
    u32 fp = 0x8cffdfe0u;     /* r15 in the body: 0x8cffe000 - 0x0c - 0x14 */
    u32 s;                    /* r13 = *(b+0x20) */
    u32 e;
    u32 prod;
    s32 r1;
    s32 r2;
    s32 r3;
    s32 go_c12;
    f32 v;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;

    wr32(fp + 0x10u, param_2);
    s = rd32(b + 0x20u);
    if (s == 0u) {
        return;
    }

    /* push r2 = fp+0xc (r15 becomes fp-4), then the arg registers are taken from
     * r15 = fp-4: r5 = fp-4+4, r6 = fp-4+0xc, r7 = fp-4+8. jsr 0x8c079768 */
    wr32(fp - 4u, fp + 0xcu);
    {
        TcArgs a = {0};
        a.r[0] = b;
        a.r[1] = fp;
        a.r[2] = fp + 8u;
        a.r[3] = fp + 4u;
        a.s[0] = fp + 0xcu;
        (void)tc_call(0x8c079768u, &a);
    }

    if ((rd32(b + 0x14u) & 0x4000u) != 0u) {
        /* bsr 0x8c076b24 (r4=*(s+4), r5=*(s+0xc)) */
        {
            TcArgs a = {0};
            a.r[0] = rd32(s + 4u);
            a.r[1] = rd32(s + 0xcu);
            v = tc_callf(0x8c076b24u, &a);
        }
        /* delay slot: fmov fr0,@(0x28,s) always executes */
        wrf32(s + 0x28u, v);
        if (fcmp_eq_zero(v) != 0u) {
            f3 = rdf32(fp + 0u);
            f2 = rdf32(fp + 4u);
            f1 = rdf32(0x8c076c40u);
            f2 = f2 - f3;
            f2 = f2 + f1;
            wrf32(s + 0x28u, f2);
        }
        /* LAB_8c076bce */
        f3 = rdf32(fp + 0u);
        f4 = rdf32(0x8c076c44u);
        f2 = rdf32(fp + 4u);
        f2 = f2 - f3;
        f3 = rdf32(s + 0x28u);
        f2 = f2 + f4;
        f2 = f2 / f3;
        r3 = sh4_ftrc(f2);
        wr32(s + 0x20u, (u32)r3);
        go_c12 = 1;
        if (r3 >= 2) {
            /* LAB_8c076bf0 */
            f1 = 1.0f;
            f3 = rdf32(fp + 8u);
            f2 = rdf32(fp + 0xcu);
            f1 = f1 + f1;
            f2 = f2 - f3;
            f0 = rdf32(0x8c0fcdfcu);
            f0 = f0 + f1;
            f2 = f2 + f4;
            f2 = f2 / f0;
            r1 = sh4_ftrc(f2);
            if (r1 < (s32)rd32(s + 0xcu)) {
                go_c12 = 0;
            }
        }
        if (go_c12 != 0) {
            /* LAB_8c076c12 */
            f3 = rdf32(fp + 0u);
            f2 = rdf32(fp + 4u);
            f1 = rdf32(0x8c076c40u);
            f2 = f2 - f3;
            f2 = f2 + f1;
            wrf32(s + 0x28u, f2);
            wr32(s + 0x20u, 1u);
        }
    } else {
        /* LAB_8c076c4c */
        f3 = rdf32(fp + 0u);
        f2 = rdf32(fp + 4u);
        f1 = rdf32(0x8c076d34u);
        f2 = f2 - f3;
        f2 = f2 + f1;
        wrf32(s + 0x28u, f2);
        wr32(s + 0x20u, 1u);
    }

    /* LAB_8c076c62 */
    f3 = rdf32(fp + 8u);
    f2 = rdf32(fp + 0xcu);
    f0 = 1.0f;
    f0 = f0 + f0;
    f2 = f2 - f3;
    f1 = rdf32(0x8c076d34u);
    f3 = rdf32(0x8c0fcdfcu);
    f3 = f3 + f0;
    f2 = f2 + f1;
    f2 = f2 / f3;
    r2 = sh4_ftrc(f2);
    wr32(s + 0x24u, (u32)r2);
    r3 = (s32)rd32(s + 0x20u);
    prod = (u32)((u32)r3 * (u32)r2);
    wr32(s + 0x1cu, prod);
    if ((s32)prod > (s32)rd32(s + 0xcu)) {
        wr32(s + 0x1cu, rd32(s + 0xcu));
    }

    /* LAB_8c076c98 .. LAB_8c076cc4 */
    if ((s32)rd32(s + 0x10u) >= (s32)rd32(s + 0xcu)) {
        wr32(s + 0x10u, rd32(s + 0xcu) - 1u);
    }
    if ((s32)rd32(s + 0x10u) < 0) {
        wr32(s + 0x10u, 0u);
    }
    if ((s32)rd32(s + 0x14u) >= (s32)rd32(s + 0xcu)) {
        wr32(s + 0x14u, rd32(s + 0xcu) - 1u);
    }
    if ((s32)rd32(s + 0x14u) < 0) {
        wr32(s + 0x14u, 0u);
    }

    /* LAB_8c076cc6 .. LAB_8c076cf0 */
    e = rd32(s + 0xcu) - rd32(s + 0x1cu);
    if ((s32)rd32(s + 0x18u) > (s32)e) {
        wr32(s + 0x18u, e);
    }

    /* jsr 0x8c0778f8 (r4=*(fp+0x10), r5=*(b+0x1c), r6=1, r7=0, s0=e) */
    wr32(fp - 4u, e);
    {
        TcArgs a = {0};
        a.r[0] = rd32(fp + 0x10u);
        a.r[1] = rd32(b + 0x1cu);
        a.r[2] = 1u;
        a.r[3] = 0u;
        a.s[0] = e;
        (void)tc_call(0x8c0778f8u, &a);
    }
    return;
}
