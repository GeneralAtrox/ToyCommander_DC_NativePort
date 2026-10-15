#include "tc_rt.h"

u32 fn_8c04f198(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 target;
    u32 result;

    wr32(0x8c0a76ac, 0);
    (void)tc_call(0x8c054df8, &args);
    (void)tc_call(0x8c04df2c, &args);

    target = rd32(0x8c0fc0c0);
    if (target != 0) {
        result = tc_call(target, &args);
        wr32(0x8c0fc0c4, rd32(0x8c0fc0c4) | result);
    }

    return rd32(0x8c0a76a8);
}
