#include "tc_rt.h"

void fn_8c056346(u32 param_1, u32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 r3;

    r3 = rd32(0x8c0fce00);
    if (r3 == 0) {
        args.r[0] = param_1;
        args.r[1] = param_2;
        args.rlo[0] = param_1;
        args.rlo[1] = param_2;
        (void)tc_call(0x8c067e88, &args);
    } else {
        wr32(param_1, 0);
        wr32(param_1 + 4, param_2);
    }
}
