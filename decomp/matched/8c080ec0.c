#include "tc_rt.h"

static u32 call_8c066a36(u32 arg)
{
    TcArgs a = {0};
    a.r[0] = arg;
    return tc_call(0x8c066a36u, &a);
}

void fn_8c080ec0(void)
{
    u32 r12 = 4u;
    u32 r13 = 0x8c0ad734u;

    do {
        (void)call_8c066a36(r13);
        r13 = r13 + 4u;
        (void)call_8c066a36(r13);
        r12 = r12 - 2u;
        r13 = r13 + 4u;
    } while ((s32)r12 > 0);
}
