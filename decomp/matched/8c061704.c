#include "tc_rt.h"

void fn_8c061704(u32 param_r4)
{
    TcArgs args = { { param_r4, 0u, 0u, 0u }, { 0.0f }, { 0u }, { 0u } };

    (void)tc_call(0x8c061500u, &args);
    (void)tc_call(0x8c0614c0u, &args);
    (void)tc_call(0x8c06162cu, &args);
    return;
}
