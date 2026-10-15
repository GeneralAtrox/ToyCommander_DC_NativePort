#include "tc_rt.h"

void fn_8c04b23c(void)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 r13 = 0x8c0da3b4u;
    s32 r12 = 128;

    do {
        args.r[0] = r13;
        (void)tc_call(0x8c04b17au, &args);
        r13 = r13 + 156u;
        args.r[0] = r13;
        (void)tc_call(0x8c04b17au, &args);
        r12 = r12 - 2;
        r13 = r13 + 156u;
    } while (r12 > 0);

    (void)tc_call(0x8c04ae34u, &args);
    return;
}
