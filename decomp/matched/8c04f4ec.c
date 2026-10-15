#include "tc_rt.h"

void fn_8c04f4ec(void)
{
    u32 frame = 0x8cffdff4u;
    TcArgs args;

    wr32(frame, rd32(0x8c0a76c4u));
    wr32(frame + 4u, rd32(0x8c0a76c8u));

    args.r[0] = 0x8c0fc0ccu;
    args.r[1] = frame;
    args.r[2] = 0u;
    args.r[3] = 0u;
    (void)tc_call(0x8c06ec80u, &args);
}
