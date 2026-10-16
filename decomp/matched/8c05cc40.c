#include "tc_rt.h"

u32 fn_8c05cc40(u32 param_1)
{
    TcArgs args = {{0x8c0a7c10u, param_1, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};
    return tc_call(0x8c06eba6u, &args);
}
