#include "tc_rt.h"

/* FPSCR.DN=1: an fcmp operand that is a denormal counts as a zero of the same sign. */
static f32 static_dn_flush(f32 x)
{
    if (x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

static int static_feq(f32 a, f32 b)
{
    return static_dn_flush(a) == static_dn_flush(b);
}

void fn_8c07a5e4(s32 param_r4, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {
        { 0u, 0u, 0u, 0u },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
        { 0u, 0u, 0u, 0u }
    };
    u32 r13;
    u32 r4;
    u32 r3;
    u32 flags;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    r13 = (u32)param_r4;

    /* prologue: add #-8,r15 gives r15 = 0x8cffdfec; locals at r15+0 and r15+4 */
    wrf32(0x8cffdff0u, param_fr4);          /* fmov fr4,@(4,r15) */
    wrf32(0x8cffdfecu, param_fr5);          /* fmov.s fr5,@r15 */

    fr4 = rdf32(0x8c07a704u);               /* literal constant */
    r4 = 0x8c0fc5dcu;
    r3 = rd32(r13 + 0x24u);
    fr5 = 1.0f;
    fr5 = fr5 + fr5;
    fr3 = (f32)(s32)r3;
    fr0 = rdf32(r4 + 0x81cu);
    fr2 = fr4;
    fr3 = fr3 * fr0;
    fr0 = fr5;
    fr2 = fr0 * fr3 + fr2;                  /* fmac fr0,fr3,fr2 */
    wrf32(r13 + 0x4cu, fr2);
    r3 = rd32(r13 + 0x28u);
    fr0 = rdf32(r4 + 0x820u);
    r4 = 0x8c0fc430u;
    fr3 = (f32)(s32)r3;
    fr3 = fr3 * fr0;
    fr0 = fr5;
    fr4 = fr0 * fr3 + fr4;                  /* fmac fr0,fr3,fr4 */
    wrf32(r13 + 0x50u, fr4);

    fr4 = rdf32(0x8c07a70cu);               /* literal constant */
    fr3 = rdf32(0x8cffdff0u);
    if (static_feq(fr4, fr3)) {
        fr3 = rdf32(0x8c07a710u);
        fr2 = rdf32(r4);
        fr1 = rdf32(r13 + 0x4cu);
        fr2 = fr2 * fr3;
        fr1 = fr1 * fr3;
        fr2 = fr2 - fr1;
        wrf32(0x8cffdff0u, fr2);
    }

    fr3 = rdf32(0x8cffdfecu);
    if (static_feq(fr4, fr3)) {
        fr3 = rdf32(0x8c07a710u);
        fr2 = rdf32(r4 + 4u);
        fr1 = rdf32(r13 + 0x50u);
        fr2 = fr2 * fr3;
        fr1 = fr1 * fr3;
        fr2 = fr2 - fr1;
        wrf32(0x8cffdfecu, fr2);
    }

    /* L664 */
    fr3 = rdf32(0x8c07a710u);
    fr4 = rdf32(0x8cffdff0u);
    flags = rd32(r13 + 0x5cu);
    fr4 = fr4 + fr3;                        /* delay slot of bt/s */
    if ((flags & 0x8u) == 0u) {
        /* L692 */
        args.fr[0] = fr4;
        fr0 = tc_callf(0x8c068140u, &args);
        wrf32(r13 + 0x3cu, fr0);
        fr3 = rdf32(r13 + 0x4cu);
        fr2 = rdf32(0x8cffdff0u);
        fr2 = fr2 + fr3;
        fr3 = 1.0f;
        fr3 = -fr3;
        fr2 = fr2 + fr3;
        wrf32(r13 + 0x44u, fr2);
    } else {
        /* L678 */
        args.fr[0] = fr4;
        fr0 = tc_callf(0x8c068140u, &args);
        wrf32(r13 + 0x44u, fr0);
        fr3 = rdf32(r13 + 0x4cu);
        fr2 = rdf32(0x8cffdff0u);
        fr2 = fr2 - fr3;
        fr3 = 1.0f;
        fr2 = fr2 + fr3;
        wrf32(r13 + 0x3cu, fr2);
    }

    /* L6ac */
    fr3 = rdf32(0x8c07a710u);
    flags = rd32(r13 + 0x5cu);
    fr4 = rdf32(0x8cffdfecu);
    fr4 = fr4 + fr3;                        /* delay slot of bt/s */
    if ((flags & 0x20u) == 0u) {
        /* L6d6 */
        args.fr[0] = fr4;
        fr0 = tc_callf(0x8c068140u, &args);
        wrf32(r13 + 0x40u, fr0);
        fr2 = rdf32(0x8cffdfecu);
        fr3 = rdf32(r13 + 0x50u);
        fr2 = fr2 + fr3;
        fr3 = 1.0f;
        fr3 = -fr3;
        fr2 = fr2 + fr3;
        wrf32(r13 + 0x48u, fr2);
    } else {
        /* L6be */
        args.fr[0] = fr4;
        fr0 = tc_callf(0x8c068140u, &args);
        wrf32(r13 + 0x48u, fr0);
        fr2 = rdf32(0x8cffdfecu);
        fr3 = rdf32(r13 + 0x50u);
        fr2 = fr2 - fr3;
        fr3 = 1.0f;
        fr2 = fr2 + fr3;
        wrf32(r13 + 0x40u, fr2);
    }
    /* epilogue: restores r12, r13, PR from the stack (no memory writes) */
}
