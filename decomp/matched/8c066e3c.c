#include "tc_rt.h"

void fn_8c066e3c(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    s32 r13 = 0;

    do {
        args.r[0] = (u32)r13;
        tc_call(0x8c066e1aU, &args);
        args.r[0] = (u32)(r13 + 1);
        tc_call(0x8c066e1aU, &args);
        r13 = r13 + 2;
    } while (r13 < 4);
}
