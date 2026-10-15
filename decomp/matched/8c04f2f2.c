#include "tc_rt.h"

void fn_8c04f2f2(void)
{
    TcArgs args = {0};
    u32 ret;

    wr32(0x8c0a76d0, 0);
    wr32(0x8c0a76d4, 0);
    wr32(0x8c0a76c4, 0);

    args.r[0] = 0x8c0fc0cc;
    args.r[1] = 8;
    args.r[2] = 5;
    (void)tc_call(0x8c06ec10, &args);

    args = (TcArgs){0};
    (void)tc_call(0x8c0b4958, &args);

    args = (TcArgs){0};
    ret = tc_call(0x8c0b497e, &args);
    wr32(0x8c0fc0e8, ret);

    wr32(0x8c0a76c0, 0);
    wr32(0x8c0a76b8, 0);
    wr32(0x8c0a76bc, rd32(0x8c0a76c0));
    wr32(0x8c0fc0dc, rd32(0x8c0a76c0));
}
