#include "tc_rt.h"

void fn_8c0299a4(u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    TcArgs args;

    /* Stack words at the first call, from @(0,r15) up: param_5, param_6, then the frame copies
       of param_5, param_2, param_3, param_4, the saved PR (return address, not visible here),
       and the entry stack word param_6. */
    args.r[0] = 0x8c0d21dc;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = param_4;
    args.fr[0] = rdf32(0x8c0a4120);
    args.fr[1] = rdf32(0x8c0c76ac);
    args.fr[2] = rdf32(0x8c0c76a8);
    args.s[0] = param_5;
    args.s[1] = param_6;
    args.s[2] = param_5;
    args.s[3] = param_2;
    args.s[4] = param_3;
    args.s[5] = param_4;
    args.s[6] = 0;
    args.s[7] = param_6;
    (void)tc_call(0x8c061070, &args);

    args.r[0] = 0x8c0d21dc;
    (void)tc_call(0x8c060f04, &args);
}
