#include "tc_rt.h"

void fn_8c061b14(u32 param_1)
{
    TcArgs args = {0};
    u32 r4;

    sh4_frchg();
    r4 = param_1;
    sh4_set_fr(10, rdf32(r4));
    r4 += 4;
    sh4_set_fr(5, rdf32(r4));
    r4 += 4;
    sh4_set_fr(0, rdf32(r4));
    sh4_set_fr(6, 0.0f);
    sh4_set_fr(2, 0.0f);
    sh4_set_fr(9, 0.0f);
    sh4_set_fr(1, 0.0f);
    sh4_set_fr(8, 0.0f);
    sh4_set_fr(4, 0.0f);

    args.r[0] = r4;
    args.fr[0] = sh4_fr(4);
    args.fr[1] = sh4_fr(5);
    args.fr[2] = sh4_fr(6);
    args.fr[3] = sh4_fr(7);
    args.fr[4] = sh4_fr(8);
    args.fr[5] = sh4_fr(9);
    args.fr[6] = sh4_fr(10);
    args.fr[7] = sh4_fr(11);
    tc_call(0x8c0613b8, &args);
    return;
}
