#include "tc_rt.h"

void fn_8c06ead6(u32 param_1)
{
    u32 r12;
    u32 r13;
    u32 r2;
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };

    r12 = param_1;
    if (rd32(r12 + 0x1c) == 0) {
        return;
    }
    r13 = rd32(r12);
    if (r13 == 0) {
        return;
    }
    do {
        r2 = rd32(r12 + 0x1c);
        a.r[0] = rd32(r13 + 4);
        (void)tc_call(r2, &a);
        r13 = rd32(r13);
    } while (r13 != 0);
}
