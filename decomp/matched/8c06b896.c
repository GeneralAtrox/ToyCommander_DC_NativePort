#include "tc_rt.h"

u32 fn_8c06b896(u32 param_1)
{
    TcArgs args;
    u32 r13;
    u32 r4;
    u32 r0;
    u8 c;

    r13 = param_1;

    args.r[0] = param_1;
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
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    args.rlo[0] = 0;
    args.rlo[1] = 0;
    args.rlo[2] = 0;
    args.rlo[3] = 0;

    r0 = tc_call(0x8c068320u, &args);

    r4 = r13 + r0;
    if (r4 == r13) {
        return r4;
    }

    for (;;) {
        c = rd8(r4);
        if (c == 0x5cu) {
            return r4 + 1u;
        }
        if (c == 0x3au) {
            return r4 + 1u;
        }
        r4 = r4 - 1u;
        if (r4 == r13) {
            return r4;
        }
    }
}
