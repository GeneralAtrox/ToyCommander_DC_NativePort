#include "tc_rt.h"

/* FPSCR.DN=1: a denormal operand counts as a zero of the same sign. */
static f32 dn_zero(f32 x)
{
    if (x != 0.0f && x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

static f32 ldf(u32 addr)
{
    return dn_zero(rdf32(addr));
}

s32 fn_8c07b614(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r6;
    u32 r2;
    u32 base;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    r5 = rd32(r4 + 4u);
    if (r5 == 0u) {
        return -2;
    }

    r6 = 0x8c0a7804u;
    fr5 = ldf(r6 + 4u);
    fr3 = ldf(r4 + 0x3cu);
    fr4 = ldf(r6);
    if (fr3 > fr4) {
        return -2;
    }
    fr3 = ldf(r4 + 0x44u);
    if (fr4 > fr3) {
        return -2;
    }
    fr3 = ldf(r4 + 0x40u);
    if (fr3 > fr5) {
        return -2;
    }
    fr3 = ldf(r4 + 0x48u);
    if (fr5 > fr3) {
        return -2;
    }

    /* 0x8c07b642 */
    /* mul.l writes MACL only: r5 gets n-1, r4 gets base + 0x54*(n-1) */
    r6 = (r5 - 1u) * 0x54u;
    base = rd32(r4 + 0x20u);
    r5 = r5 - 1u;
    r4 = base + r6;
    if ((s32)r5 < 0) {
        return -1;
    }
    r6 = 0x400u;

    /* 0x8c07b658 */
    for (;;) {
        r2 = rd32(r4 + 0x14u);
        if ((r2 & r6) == 0u) {
            fr3 = ldf(r4);
            if (!(fr3 > fr4)) {
                fr3 = ldf(r4 + 4u);
                if (!(fr3 > fr5)) {
                    fr3 = ldf(r4 + 8u);
                    if (!(fr4 > fr3)) {
                        fr3 = ldf(r4 + 0xcu);
                        if (!(fr5 > fr3)) {
                            if (rd32(r4 + 0x1cu) == 0xffffffffu) {
                                return -1;
                            }
                            return (s32)r5;
                        }
                    }
                }
            }
        }

        /* 0x8c07b686 */
        r5 = r5 - 1u;
        r4 = r4 - 0x54u;
        if ((s32)r5 < 0) {
            return -1;
        }
    }
}
