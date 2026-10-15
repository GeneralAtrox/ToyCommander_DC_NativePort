#include "tc_rt.h"

u32 fn_8c04c1f0(void)
{
    TcArgs args = {0};
    u32 target;
    u32 p;

    tc_call(0x8c04f1fe, &args);
    target = rd32(0x8c0fd7c0);
    if (target != 0) {
        tc_call(target, &args);
    }
    tc_call(0x8c066ada, &args);
    p = rd32(0x8c0fd888);
    if ((rd8(p + 4) & 0x8) != 0 || rd32(0x8c0fc0c4) != 0) {
        wr32(0x8c0df1f4, 1);
    }
    return rd32(0x8c0df1f4);
}
