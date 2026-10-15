#include "tc_rt.h"

void fn_8c033f30(u32 param_1, s32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 obj;
    u32 a;
    u32 b;

    obj = rd32((u32)param_2 + 0x108u);
    if (rd32(obj + 0x34u) != 0) {
        if ((rd8(obj + 0x30u) & 1u) == 0) {
            a = rd32(obj + 0x24u);
            b = rd32(obj + 0x28u);
            wr32(param_1, a);
            wr32(param_1 + 4u, b);
            wr32(param_1 + 8u, rd32(obj + 0x2cu));
        } else {
            args.r[0] = obj;
            (void)tc_callf(0x8c061498u, &args);
            args.r[0] = rd32(obj + 0x34u) + 0xcu;
            (void)tc_callf(0x8c061c58u, &args);
            args.r[0] = param_1;
            (void)tc_call(0x8c061488u, &args);
        }
    }
}
