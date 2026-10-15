#include "tc_rt.h"

void fn_8c0112b6(void)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 p;
    u32 node;
    u32 ret;

    p = rd32(0x8c0c78a0u);
    if (rd32(p + 0x114u) == 0u) {
        return;
    }
    node = rd32(p + 0x108u);
    while (node != 0u) {
        args.r[0] = node;
        ret = tc_call(0x8c0456beu, &args);
        if (ret == 0u) {
            node = rd32(node + 0xa50u);
        } else {
            node = rd32(rd32(0x8c0c78a0u) + 0x108u);
        }
    }
}
