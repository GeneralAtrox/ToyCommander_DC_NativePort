#include "tc_rt.h"

void fn_8c027b56(s32 param_2)
{
    TcArgs args = { { 0 }, { 0 }, { 0 } };
    u32 a;
    u32 b;
    s32 ftrc_f1;
    s32 ftrc_f2;

    if (param_2 != 0) {
        a = rd32((u32)param_2 + 0x10c);
        b = rd32(a + 0x54);
        ftrc_f1 = sh4_ftrc(rdf32(0x8c0fc434));
        args.fr[1] = rdf32(0x8c0c76ac);
        args.fr[2] = rdf32(0x8c0c76a8);
        ftrc_f2 = sh4_ftrc(rdf32(0x8c0fc430));
        args.fr[0] = rdf32(0x8c0a4120);
        args.r[0] = 0x8c0d21dc;
        args.r[1] = 0;
        args.r[2] = 0;
        args.r[3] = (u32)ftrc_f2;
        args.s[0] = (u32)ftrc_f1;
        args.s[1] = b;
        args.s[2] = a;
        tc_call(0x8c061070, &args);
    }
    wr32(0x8c0a5e60, (u32)param_2);
}
