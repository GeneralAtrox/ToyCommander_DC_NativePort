#include "tc_rt.h"

void fn_8c0327d8(void)
{
    TcArgs args = {0};
    u32 sp;
    u32 r0;

    sp = 0x8cffe000u - 0x18u;
    args.r[0] = rd32(0x8c0a7298u);
    args.r[1] = 0x8c09faccu;
    args.r[2] = sp;
    r0 = tc_call(0x8c0b0fe6u, &args);
    if (r0 == 0) {
        args.r[0] = 0x8c0d5418u;
        args.r[1] = sp + 0xau;
        args.r[2] = 0x8u;
        (void)tc_call(0x8c04efa8u, &args);
        return;
    }
    wr32(0x8c0a72acu, 0xffffffffu);
}
