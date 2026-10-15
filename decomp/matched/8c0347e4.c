#include "tc_rt.h"

void fn_8c0347e4(u32 param_2)
{
    u32 sp = 0x8cffdfecu;
    TcArgs args;
    u32 i;

    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
    }

    /* 8c0347e6..8c0347ec: r5 = r4, fr4 = literal, sp = r15 */
    args.r[0] = sp;
    args.r[1] = param_2;
    args.fr[0] = rdf32(0x8c034828u);
    (void)tc_call(0x8c033ecc, &args);

    args.r[0] = param_2;
    args.r[1] = sp;
    (void)tc_call(0x8c033ee6, &args);

    args.r[0] = param_2;
    args.r[1] = sp;
    (void)tc_call(0x8c033f04, &args);
}
