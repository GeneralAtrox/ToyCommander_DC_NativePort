#include "tc_rt.h"

void fn_8c0504fa(u32 param_1)
{
    TcArgs a = {0};
    u32 i;

    if (param_1 == 0) {
        return;
    }
    i = 0;
    if (rd32(param_1) != 0) {
        do {
            a.r[0] = rd32(param_1 + 8) + ((i * 5u) << 2);
            (void)tc_call(0x8c050476u, &a);
            i = i + 1;
        } while (i < rd32(param_1));
    }
    if (rd32(param_1 + 8) != 0) {
        a.r[0] = rd32(param_1 + 8);
        (void)tc_call(0x8c04f102u, &a);
    }
    a.r[0] = param_1;
    (void)tc_call(0x8c04f102u, &a);
}
