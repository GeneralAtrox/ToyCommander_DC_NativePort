#include "tc_rt.h"

void fn_8c04a676(void)
{
    u32 i = 0;
    TcArgs args;

    do {
        args.r[0] = 0x8c0d99a8u + i * 0x24u;
        args.r[1] = 0x24u;
        (void)tc_call(0x8c04eed8u, &args);
        i = i + 1u;

        args.r[0] = 0x8c0d99a8u + i * 0x24u;
        args.r[1] = 0x24u;
        (void)tc_call(0x8c04eed8u, &args);
        i = i + 1u;
    } while ((s32)i < 0x40);
}
