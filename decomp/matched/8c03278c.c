#include "tc_rt.h"

void fn_8c03278c(void)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 value;

    value = rd32(0x8c0a61bcu);
    if (value != 0u) {
        args.r[0] = value;
        (void)tc_call(0x8c04f102u, &args);
        wr32(0x8c0a61bcu, 0u);
    }
}
