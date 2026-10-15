#include "tc_rt.h"

void fn_8c017e20(u32 param_2, u32 param_r6)
{
    u32 r2;
    u32 r1;
    TcArgs args = {{0}, {0}};

    r2 = rd32(0x8c0a4110);
    if ((r2 & 0x800) == 0) {
        args.fr[0] = rdf32(0x8c017ef8);
        args.r[0] = 0x8c0c6c94;
        args.r[1] = param_2 & 0x00ffffff;
        args.r[2] = param_r6;
        (void)tc_call(0x8c051e54, &args);
        wr32(0x8c0c6cac, 0);
        r1 = rd32(0x8c0a4110);
        r1 = r1 | 0x800;
        wr32(0x8c0a4110, r1);
        wr32(0x8c0c6cb0, 0);
    }
}
