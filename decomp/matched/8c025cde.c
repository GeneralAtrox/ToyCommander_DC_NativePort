#include "tc_rt.h"

void fn_8c025cde(void)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 node;
    u32 obj;

    args.r[0] = 0;
    (void)tc_call(0x8c053f54, &args);

    node = rd32(rd32(0x8c0c78a0) + 492);
    while (node != 0) {
        obj = rd32(node + 264);
        if ((rd32(obj + 0x30) & 0x80000001) == 0x80000001) {
            args.r[0] = obj;
            (void)tc_call(0x8c053f18, &args);
            return;
        }
        node = rd32(rd32(node + 268) + 0x78);
    }
}
