#include "tc_rt.h"

/* fabs: clear the sign bit, so NaN inputs match the FPU result bit for bit. */
static f32 fabs_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

s32 fn_8c04b438(s32 param_1, s32 param_2)
{
    /* r15 is 0x8cffe000 at entry; param_2 is spilled at r15 - 16 */
    u32 frame = 0x8cffdff0u;
    u32 base = (u32)param_1;
    u32 q;
    TcArgs args;
    s32 r13 = 0x40;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    s32 fpul;
    u32 r0;
    s32 v;

    wr32(frame, (u32)param_2);
    if (rd32(base + 0x10u) == 0u) {
        return r13;
    }

    q = rd32(frame);
    args.r[0] = base + 0x3cu + q * 12u;
    (void)tc_call(0x8c063588u, &args);

    q = rd32(frame);
    fr3 = fabs_bits(sh4_fr(13));
    fr2 = rdf32(base + 0x14u + q * 4u);
    fr2 = fr2 - fr3;
    fr3 = 1.0f;
    if (1.0f > fr2) {
        return r13;
    }

    args.fr[0] = sh4_fr(12);
    args.fr[1] = sh4_fr(14);
    fr0 = tc_callf(0x8c067fe0u, &args);

    fr3 = rdf32(0x8c04b5acu);
    fr0 = fr0 * fr3;
    fpul = sh4_ftrc(fr0);

    args.r[0] = (u32)fpul;
    r0 = tc_call(0x8c067f80u, &args);

    v = 0x7f - ((s32)r0 >> 8);
    if (v < 0) {
        v = 0;
    }
    return v;
}
