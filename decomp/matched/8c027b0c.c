#include "tc_rt.h"

void fn_8c027b0c(void)
{
    TcArgs args = {0};
    u32 r13 = 0x8c0c763c;
    s32 fpul_a;
    s32 fpul_b;
    f32 fr3;

    fr3 = rdf32(0x8c027bfc);
    wrf32(r13 + 0x70, fr3);
    fr3 = rdf32(0x8c027c00);
    wrf32(r13 + 0x6c, fr3);
    fr3 = rdf32(0x8c0fc434);
    fpul_a = sh4_ftrc(fr3);
    fr3 = rdf32(0x8c0fc430);
    fpul_b = sh4_ftrc(fr3);

    args.r[0] = r13 + 0x14;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = (u32)fpul_b;
    args.fr[0] = rdf32(0x8c0a4120);
    args.fr[1] = rdf32(r13 + 0x70);
    args.fr[2] = rdf32(r13 + 0x6c);
    args.s[0] = (u32)fpul_a;
    args.s[1] = 9000;
    (void)tc_call(0x8c061070, &args);
}
