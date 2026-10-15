#include "tc_rt.h"

void fn_8c027dba(void)
{
    TcArgs args;
    u32 base;
    u32 dst;
    u32 tmp;

    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    base = 0x8c0c763c;
    wr32(0x8c0c78a0, base);
    tmp = rd32(base);
    dst = 0x8c0fc3c8;
    wr32(dst, tmp);
    tmp = rd32(base + 4);
    wr32(dst + 4, tmp);
    tmp = rd32(base + 8);
    wr32(dst + 8, tmp);

    (void)tc_call(0x8c027ba6, &args);
    (void)tc_call(0x8c0382ee, &args);
}
