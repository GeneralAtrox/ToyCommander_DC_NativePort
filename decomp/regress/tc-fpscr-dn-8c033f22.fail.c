#include "tc_rt.h"

/* Single-precision square root, the fsqrt FRn instruction. */
f32 sqrtf(f32 x);

/* FAIL fixture: a denormal callee result is square-rooted from its bits as if FPSCR.DN were 0. The SH-4 runs with
 * DN=1, where fsqrt treats a denormal input as zero (the oracle and the runtime's DAZ|FTZ both model that). */
f32 fn_8c033f22(u32 param_r4)
{
    TcArgs args;
    union { f32 f; u32 u; } v;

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

    v.f = tc_callf(0x8c0612e4u, &args);
    if ((v.u & 0x7f800000u) == 0u && (v.u & 0x007fffffu) != 0u) {
        /* sqrt(m * 2^-149) = sqrt(m) * 2^-74.5 */
        return sqrtf((f32)(v.u & 0x007fffffu)) * 3.7433921e-23f;
    }
    return sqrtf(v.f);
}
