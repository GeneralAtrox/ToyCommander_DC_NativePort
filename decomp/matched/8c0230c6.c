#include "tc_rt.h"

void fn_8c0230c6(f32 param_1)
{
    f32 fr2;
    f32 fr3;
    s32 r13;
    s32 r4;
    u32 r2;
    TcArgs args;

    fr2 = param_1;
    fr3 = rdf32(0x8c023138u);
    fr2 = fr2 * fr3;
    r13 = sh4_ftrc(fr2);
    if (r13 < 0) {
        r13 = 0;
    } else if (r13 > 127) {
        r13 = 127;
    }
    r2 = rd32(0x8c0a6028u);
    if (r2 == 0u) {
        fr2 = 1.0f;
        fr3 = (f32)r13;
        fr3 = fr3 * fr2;
        r4 = sh4_ftrc(fr3);
    } else {
        r4 = r13;
    }
    args.r[0] = (u32)r4;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = param_1;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    tc_call(0x8c04a8b4u, &args);
    return;
}
