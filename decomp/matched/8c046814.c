#include "tc_rt.h"

void fn_8c046814(void)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 r4;
    u32 r13;
    u32 r12;
    s32 r3;

    r4 = rd32(0x8c0c78a0u);
    if (rd32(r4 + 500u) == 0u) {
        return;
    }
    r13 = rd32(r4 + 492u);
    if (r13 == 0u) {
        return;
    }
    do {
        r12 = rd32(r13 + 268u);
        r3 = (s32)rd32(r12 + 84u);
        if (r3 > 0) {
            args.r[0] = r13 + 164u;
            (void)tc_call(0x8c044156u, &args);
        }
        r13 = rd32(r12 + 120u);
    } while (r13 != 0u);
}
