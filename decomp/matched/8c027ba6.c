#include "tc_rt.h"

void fn_8c027ba6(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r1;
    u32 r4;

    r4 = rd32(0x8c0a5e60u);
    if (r4 != 0u) {
        r1 = rd32(r4 + 0x108u);
        args.r[0] = 0x8c0d21dcu;
        (void)tc_call(0x8c060f04u, &args);
        args.r[0] = r1;
        (void)tc_call(0x8c0610f6u, &args);
        return;
    }
    args.r[0] = 0x8c0c7650u;
    (void)tc_call(0x8c060f04u, &args);
}
