#include "tc_rt.h"

/* Single-precision square root, the fsqrt FRn instruction. */
f32 sqrtf(f32 x);

/* FAIL fixture: fsqrt rounded to NEAREST, as if FPSCR.RM were 0. Toy Commander runs with RM=1 (round toward zero);
 * the oracle models it (target.json "fpscr_model") and the runner rounds toward zero (MXCSR.RC from vectors.txt line
 * P), so sqrtf below gives the toward-zero root r. This version then rounds up to the next float when the root lies
 * above the midpoint m of r and that float: x > m*m, compared exactly in integers. Under round-to-nearest (the
 * oracle before fpscr_model) the correction never fires and this C equals the pass fixture. */
static f32 sqrt_nearest(f32 x)
{
    union { f32 f; u32 u; } vx, vr;
    vx.f = x;
    vr.f = sqrtf(x);
    if ((vx.u & 0x80000000u) != 0u || (vx.u & 0x7f800000u) == 0u || (vx.u & 0x7f800000u) == 0x7f800000u) {
        return vr.f; /* negative, zero, denormal (zero under DN=1), infinite or NaN */
    }
    {
        u64 mr = (u64)((vr.u & 0x007fffffu) | 0x00800000u);
        u64 mx = (u64)((vx.u & 0x007fffffu) | 0x00800000u);
        s32 er = (s32)((vr.u >> 23) & 0xffu) - 127;
        s32 ex = (s32)((vx.u >> 23) & 0xffu) - 127;
        u64 a = (2u * mr + 1u) * (2u * mr + 1u); /* m*m = a * 2^(2*er - 48) */
        s32 shift = ex - 2 * er + 25;            /* x = mx * 2^(ex - 23) = (mx << shift) * 2^(2*er - 48) */
        if (shift >= 0 && shift < 40 && (mx << shift) > a) vr.u += 1u;
    }
    return vr.f;
}

f32 fn_8c033f22(u32 param_r4)
{
    TcArgs args;
    f32 result;

    args.r[0] = param_r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    result = tc_callf(0x8c0612e4u, &args);
    return sqrt_nearest(result);
}
