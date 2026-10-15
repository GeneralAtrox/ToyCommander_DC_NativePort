#include "tc_rt.h"

void fn_8c04bebe(void)
{
    TcArgs args = {0};
    u32 r13;
    s32 r12;

    r13 = 0x8c0da3b4u;
    r12 = 128;
    do {
        args.r[0] = r13;
        (void)tc_call(0x8c04be42u, &args);
        r13 += 156u;
        args.r[0] = r13;
        (void)tc_call(0x8c04be42u, &args);
        r12 += -2;
        r13 += 156u;
    } while (r12 > 0);
}
