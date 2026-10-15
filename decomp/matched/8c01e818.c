#include "tc_rt.h"

u32 fn_8c01e818(void)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    tc_call(0x8c025bd8u, &args);
    return 0u;
}
