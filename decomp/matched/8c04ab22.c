#include "tc_rt.h"

u32 fn_8c04ab22(u32 param_1)
{
    TcArgs args = { { 0x8c0a7328u, param_1, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u8 first;

    if (param_1 == 0u) {
        return 0u;
    }
    first = rd8(param_1);
    if (first == 0u) {
        return 0u;
    }
    return tc_call(0x8c06e9b0u, &args);
}
