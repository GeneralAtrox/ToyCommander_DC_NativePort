#include "tc_rt.h"

void fn_8c015938(u32 param_2, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    args.r[0] = 0x8c0c6c4cu;
    args.r[1] = param_2;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = rdf32(0x8c015a7cu);
    tc_call(0x8c015644u, &args);
}
