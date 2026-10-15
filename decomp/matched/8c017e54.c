#include "tc_rt.h"

void fn_8c017e54(u32 param_2, u32 param_r6)
{
    TcArgs args = {{0}, {0}, {0}};
    u32 flags;

    flags = rd32(0x8c0a4110);
    if ((flags & 0x1000) == 0) {
        args.r[0] = 0x8c0c6c94;
        args.r[1] = param_2 | 0xff000000;
        args.r[2] = param_r6;
        args.fr[0] = rdf32(0x8c017ef8);
        tc_call(0x8c051e54, &args);

        wr32(0x8c0c6cac, 0);
        flags = rd32(0x8c0a4110);
        wr32(0x8c0a4110, flags | 0x1000);
        wr32(0x8c0c6cb0, 0);
    }
}
